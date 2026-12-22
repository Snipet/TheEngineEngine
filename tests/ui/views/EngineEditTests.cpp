// tests/ui/views/EngineEditTests.cpp: the cylinder in ENGINE taken by hand (package IE-3; docs/handoffs/ie3.md), the
// pilot behind `--pilot engine`:
//
//   ui.engine.edit.today        what the default stage draws of a four-stroke's cylinder, your own engine and a listed
//                               one: goldens made from the stage as it was before the pilot; they never move for it
//   ui.engine.edit.stage        the pilot's stage: dimensioned, no text out of place, at rest nothing drawn again; a
//                               two-stroke's is the default's
//   ui.engine.edit.hold         a hand on a handle: the scale and top dead centre stand, the wall moves by what the bore did,
//                               the old outline a ghost; let go, it fits again
//   ui.engine.edit.drag         each handle by the mouse, one step a drag, Escape none; the driver's keys never taken
//   ui.engine.edit.type         "86 x 86", in either unit, refused in words
//   ui.engine.edit.keys         the same with the keyboard alone
//   ui.engine.edit.frame        in the application's frame: no card over the drawing, the driver keeps the keys
//   ui.engine.edit.said         every limit of the plan's row reached and said; the doubts
//   ui.engine.edit.a11y         four sliders, named, that move
//   ui.engine.edit.units        the piston speed in ft/min, number and unit
//   ui.engine.edit.inks         each amber figure and each dim size by its ink, on both themes (a golden records no colour)
//   ui.engine.edit.arithmetic   a listed engine's size: two fields, one step, read back as written (86 x 86 exactly)
//   ui.engine.edit.limits       every stop is where the simulator would hold the size silently, and says why
//   ui.engine.edit.figures      the piston speed follows the stroke at once
//   ui.engine.edit.framedoc     the document a stage sees: what makes it ask again, and that a refusal is the document's own
//   ui.engine.edit.asks         the document's revision asked once a frame, once more to draw, both stages; no change missed
#include "GestureWatch.h"
#include "ViewKit.h"

#include "app/Look.h"
#include "app/ViewWorkspace.h"
#include "views/engine/CylinderEdit.h"
#include "views/engine/EngineModel.h"
#include "views/engine/EngineWorkspace.h"
#include "views/engine/FrameDoc.h"

#include "kit/handles/Handles.h"

#include <funkgui/canvas/Prim.h>

namespace tee::test::u2
{
    std::string textFaults(const funkgui::PrimList& prims, const funkgui::Rect& stage, const std::vector<funkgui::Rect>& panels);
}

namespace
{
    using namespace tee::test::views;
    namespace en = tee::ui::engine;
    using tee::ui::FieldInfo;
    using tee::ui::FieldKind;
    using tee::ui::MemoryDoc;
    using tee::ui::Quantity;

    // The demo's fields with the engine's as the real Spec has them (sim/spec/engine.fm 38-90: paths, ranges, defaults):
    // the layout list, the custom switch, the two dials, and your own engine's bore, stroke and rod.
    std::vector<FieldInfo> specFields(const MemoryDoc& demo)
    {
        std::vector<FieldInfo> out;
        for (int i = 0; i < demo.count(); ++i)
        {
            const std::string& p = demo.info(i).path;
            if (p != "engine.layout" && p != "engine.bore" && p != "engine.stroke" && p != "engine.rod" && p != "engine.compression"
                && p != "ecu.limiter")
                out.push_back(demo.info(i));
        }
        const auto add = [&](const char* path, double lo, double hi, double def, const char* label, Quantity q) {
            FieldInfo f;
            f.path = path;
            f.min = lo;
            f.max = hi;
            f.def = def;
            f.label = label;
            f.quantity = q;
            out.push_back(f);
        };
        add("engine.displacement", 0.00005, 0.03, 0.00576, "Displacement", Quantity::volume);
        add("engine.boreStroke", 0.5, 2.0, 1.0, "Bore / stroke", Quantity::ratio);
        add("engine.compression", 6.0, 25.0, 10.0, "Compression", Quantity::ratio);
        out.back().decimals = 1;
        add("engine.bore", 0.0, 0.25, 0.0, "Bore", Quantity::length);
        add("engine.stroke", 0.0, 0.25, 0.0, "Stroke", Quantity::length);
        add("engine.rodLength", 0.0, 0.6, 0.0, "Rod length", Quantity::length);
        if (demo.find("engine.redlineSpeed") < 0)
            add("engine.redlineSpeed", 0.0, 2000.0, 0.0, "Redline", Quantity::rotation);
        if (demo.find("engine.redlineTrim") < 0)
            add("engine.redlineTrim", -3000.0, 3000.0, 0.0, "Redline trim", Quantity::none);
        for (int i = 0; i < 4; ++i)   // a four's pins and firing turns
        {
            add(("engine.pin[" + std::to_string(i) + "]").c_str(), 0.0, 360.0, 0.0, "Pin", Quantity::none);
            add(("engine.fireRev[" + std::to_string(i) + "]").c_str(), 0.0, 1.0, 0.0, "Fires in turn", Quantity::none);
        }
        FieldInfo custom;
        custom.path = "engine.custom";
        custom.kind = FieldKind::toggle;
        custom.label = "Custom";
        out.push_back(custom);
        FieldInfo layout;
        layout.path = "engine.layout";
        layout.kind = FieldKind::choice;
        layout.max = en::kPresetCount - 1;
        layout.def = en::presetByName("Inline 4");
        layout.label = "Layout";
        for (int i = 0; i < en::kPresetCount; ++i)
            layout.choices.push_back(en::presetName(i));
        out.push_back(layout);
        return out;
    }

    // A stage over such a document. `own`: an engine of your own (86 x 86, a 143 mm rod); else a listed one.
    struct EditRig
    {
        tee::ui::DemoRig demo;
        MemoryDoc doc;
        tee::ui::WorkspaceContext ctx;
        std::unique_ptr<tee::ui::Workspace> ws;
        std::unique_ptr<tee::test::GestureWatch> watch;   // no script here leaves a gesture open
        std::unique_ptr<funkgui::HeadlessHost> host;
        tee::test::GestureWatch::End end;

        EditRig(tee::ui::WorkspaceFactory make, bool own, FrameSize size, float dpi = 1.0f, double crank = 60.0)
            : doc(specFields(demo.doc)), ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app }
        {
            set("engine.displacement", 0.0019984);   // a 2.0 L four, a little over square
            set("engine.boreStroke", 1.05);
            if (own)
            {
                set("engine.custom", 1.0);
                set("engine.cylinders", 4.0);
                set("engine.bore", 0.086);
                set("engine.stroke", 0.086);
                set("engine.rodLength", 0.143);
                set("engine.pin[1]", 180.0);   // 1-3-4-2
                set("engine.pin[2]", 180.0);
                set("engine.fireRev[1]", 1.0);
                set("engine.fireRev[3]", 1.0);
            }
            demo.engine.set("engine.crank", crank);
            ws = make(ctx);
            watch = std::make_unique<tee::test::GestureWatch>(*ws, doc, TEE_GESTURE_FAIL);
            host = std::make_unique<funkgui::HeadlessHost>(*watch, 0, dpi);
            end.of(*watch);
            const int w = size == FrameSize::smallest ? 1100 : 1600, h = size == FrameSize::smallest ? 700 : 1000;
            host->resize(w, h);
            ws->place(tee::ui::AppFrame::stageFor(w, h));
            host->tick(60);
        }
        void set(const char* path, double v)
        {
            const int i = doc.find(path);
            CHECK_MSG(i >= 0, path);
            if (i >= 0)
                doc.set(i, v);
        }
        double get(const char* path) const { return doc.get(doc.find(path)); }
        std::string faults() { return tee::test::u2::textFaults(TEE_DRAW(*host), ws->stage(), tee::ui::enginePanels(*ws)); }
        std::pair<std::uint64_t, std::uint64_t> print()
        {
            const funkgui::Fingerprint f = funkgui::fingerprint(TEE_DRAW(*host));
            return { f.geometry, f.text };
        }
    };

    const char* sizeName(FrameSize s) { return s == FrameSize::smallest ? "small" : "large"; }

    VIEW_TEST(testEngineEditToday, "engine.edit.today")
    {
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            for (const bool own : { true, false })
            {
                EditRig rig(tee::ui::makeEngineWorkspace, own, size);
                const std::string tag = std::string(own ? "own" : "listed") + "." + sizeName(size);
                CHECK_MSG(rig.faults().empty(), tag + ": " + rig.faults());
                golden("engine.edit.today." + tag, *rig.host);
            }
        // the figures behind them
        EditRig own(tee::ui::makeEngineWorkspace, true, FrameSize::smallest), listed(tee::ui::makeEngineWorkspace, false, FrameSize::smallest);
        const en::EngineSize a = en::sizeOf(own.doc), b = en::sizeOf(listed.doc);
        CHECK(a.kind == en::SizeKind::customBore && b.kind == en::SizeKind::preset && a.count == 4 && b.count == 4);
        CHECK_NEAR(a.total * 1e6, 1998.23, 0.01);
        CHECK_NEAR(b.bore * 1e3, 87.4126, 0.0001);
        CHECK_NEAR(b.stroke * 1e3, 83.2501, 0.0001);
        CHECK_NEAR(en::cylinderOf(own.doc, en::layoutOf(own.doc)).rod, 0.143, 1e-12);
        CHECK_NEAR(en::cylinderOf(listed.doc, en::layoutOf(listed.doc)).rod, 1.65 * b.stroke, 1e-12);
        return 0;
    }

    // Fails under: a dimension's number over other text; a pilot that dimensions a two-stroke; a stage that never rests.
    VIEW_TEST(testEngineEditStage, "engine.edit.stage")
    {
        CHECK(tee::ui::pilotFactory("engine") == &tee::ui::makeEnginePilotWorkspace);
        for (const FrameSize size : { FrameSize::smallest, FrameSize::large })
            for (const bool own : { true, false })
            {
                EditRig rig(tee::ui::makeEnginePilotWorkspace, own, size);
                const std::string tag = std::string(own ? "own" : "listed") + "." + sizeName(size);
                CHECK_MSG(rig.faults().empty(), tag + ": " + rig.faults());
                golden("engine.edit." + tag, *rig.host);
                const std::uint64_t k = rig.ws->drawKey();
                rig.host->tick(60);
                CHECK_MSG(rig.ws->drawKey() == k && !rig.ws->moving(), tag + ": the stage at rest asks to be drawn");
                CHECK(tee::ui::engineSection(*rig.ws).scale > 0.0);
                // round the cycle, no number meets another
                for (double crank = 0.0; crank < 720.0; crank += 45.0)
                {
                    rig.demo.engine.set("engine.crank", crank);
                    rig.host->tick(2);
                    CHECK_MSG(rig.faults().empty(), tag + " at " + std::to_string(crank) + ": " + rig.faults());
                }
            }
        // a two-stroke, and a rotary: the default's stage, to the primitive
        for (const char* what : { "engine.cycle", "engine.layout" })
        {
            EditRig a(tee::ui::makeEngineWorkspace, true, FrameSize::large), b(tee::ui::makeEnginePilotWorkspace, true, FrameSize::large);
            for (EditRig* r : { &a, &b })
            {
                const bool rotary = std::string_view(what) == "engine.layout";
                if (rotary)
                    r->set("engine.custom", 0.0);
                r->set(what, rotary ? en::kPresetCount - 1 : 1.0);
                r->host->tick(5);
            }
            CHECK_MSG(a.print() == b.print(), what);
            CHECK(tee::ui::engineSection(*b.ws).scale == 0.0);
        }
        return 0;
    }

    // The handles in Tab's order (EngineWorkspace.h).
    enum Handle { kBore, kStroke, kRod, kCompression };
    constexpr const char* kHandleNames[] = { "Bore", "Stroke", "Rod", "Compression" };

    // The pilot's stage with a hand on it.
    struct Hand
    {
        EditRig rig;
        funkgui::Point last{};
        explicit Hand(bool own, FrameSize size = FrameSize::large) : rig(tee::ui::makeEnginePilotWorkspace, own, size) {}
        const tee::ui::HandleSet& set() const { return *tee::ui::engineHandles(*rig.ws); }
        tee::ui::EngineSectionPlaces at() const { return tee::ui::engineSection(*rig.ws); }
        en::BoreStroke size() const { return en::sizeNow(rig.doc); }
        bool derived(int h) const { return set().derivedNow(h, h != kBore); }   // (the bore goes along x, the rest along y)
        funkgui::Point grip(int h) const { return { set().gripRect(h).centreX(), set().gripRect(h).centreY() }; }
        // The handle taken and moved by this many px, still held.
        void take(int h, float dx, float dy, bool shift = false)
        {
            const funkgui::Point g = grip(h);
            funkgui::Mods m;
            m.shift = shift;
            rig.host->press(g.x, g.y, m);
            for (int i = 1; i <= 10; ++i)
            {
                funkgui::PointerEvent e;   // (the host's moveTo sends no modifier)
                e.x = g.x + dx * static_cast<float>(i) / 10.0f;
                e.y = g.y + dy * static_cast<float>(i) / 10.0f;
                e.mods = m;
                last = { e.x, e.y };
                rig.watch->pointerDrag(e);
                rig.host->tick(1);
            }
        }
        void letGo()
        {
            rig.host->moveTo(last.x, last.y);   // (where the hand is: release() ends at the host's own last place)
            rig.host->release();
            rig.host->tick(3);
        }
        // Tab until this handle has the keys.
        bool tabTo(int h)
        {
            for (int i = 0; i < 24 && !(set().takesAllKeys() && set().focused() == h); ++i)
                PRESS_KEYS(*rig.host, "tab");
            rig.host->tick(2);
            return set().takesAllKeys() && set().focused() == h;
        }
    };

    // Fails under: the scale refitted while a hand is on a handle; top dead centre moving with the head; no ghost.
    VIEW_TEST(testEngineEditHold, "engine.edit.hold")
    {
        Hand h(true);
        const tee::ui::EngineSectionPlaces at = h.at();
        const float mm = static_cast<float>(at.scale * 1e-3);
        const auto still = [&](const tee::ui::EngineSectionPlaces& b) { return b.held && b.scale == at.scale && b.tdcY == at.tdcY && b.centreX == at.centreX; };
        h.take(kBore, 7.0f * mm, 0.0f);   // 7 mm of wall: 14 of bore
        CHECK(h.set().held() == kBore);
        CHECK_NEAR(h.size().bore, 0.100, 0.0);
        tee::ui::EngineSectionPlaces b = h.at();
        CHECK(still(b) && b.deckY == at.deckY);
        CHECK_NEAR(b.wallX - at.wallX, 0.007 * at.scale, 0.01);
        CHECK_NEAR(h.grip(kBore).x - at.wallX, 7.0f * mm, 1.0);   // the grip is under the hand
        CHECK_MSG(h.rig.host->cursor() == funkgui::Cursor::leftRight, "the cursor does not say which way");
        golden("engine.edit.held.bore", *h.rig.host);
        h.letGo();
        b = h.at();
        CHECK(!b.held && b.scale != at.scale);
        CHECK_MSG(h.rig.faults().empty(), h.rig.faults());
        h.rig.doc.undo();
        h.rig.host->tick(3);
        CHECK(h.at().scale == at.scale);
        h.take(kStroke, 0.0f, 11.0f * mm);   // (to 97 mm; at 96 its redline is 7812.5 rpm, which a last bit prints as 7812 or 7813)
        {
            // let go, with nothing in the build moved, the stage asks to be drawn: its ghost goes and it fits again
            Hand k(true);
            k.take(kBore, 7.0f * mm, 0.0f);
            const std::uint64_t held = k.rig.ws->drawKey(), rev = k.rig.doc.revision();
            k.letGo();
            CHECK_MSG(k.rig.doc.revision() == rev && k.rig.ws->drawKey() != held, "the held picture would stay");
        }
        b = h.at();
        CHECK_NEAR(h.size().stroke, 0.097, 0.0);
        CHECK(still(b) && b.wallX == at.wallX);
        CHECK_NEAR(b.bdcY - at.bdcY, 0.011 * at.scale, 0.01);
        CHECK_NEAR(b.crankY - at.crankY, 0.0055 * at.scale, 0.01);   // the crank follows
        golden("engine.edit.held.stroke", *h.rig.host);
        h.letGo();
        h.rig.doc.undo();
        h.rig.host->tick(3);
        h.take(kRod, 0.0f, 17.0f * mm);
        b = h.at();
        CHECK_NEAR(h.rig.get("engine.rodLength"), 0.160, 0.0);
        CHECK(still(b) && b.bdcY == at.bdcY);
        CHECK_NEAR(b.crankY - at.crankY, 0.017 * at.scale, 0.01);
        h.letGo();
        h.rig.doc.undo();
        h.rig.host->tick(3);
        // the deck comes down a quarter of the hand's way: 2 mm of a clearance of 86 / 9
        h.take(kCompression, 0.0f, 8.0f * mm);
        b = h.at();
        CHECK_NEAR(h.rig.get("engine.compression"), 12.4, 0.0);   // 1 + 86 / (9.556 - 2)
        CHECK(still(b) && b.crankY == at.crankY);
        CHECK_NEAR(b.deckY - at.deckY, 2.0f * mm, 0.1);
        h.letGo();
        // the wheel over a grip: the scale stands until its burst has rested, so the grip stays under the pointer
        h.rig.doc.undo();
        h.rig.host->tick(3);
        const funkgui::Point g = h.grip(kBore);
        h.rig.host->wheel(g.x, g.y, 1.0f);
        h.rig.host->tick(2);
        CHECK_NEAR(h.size().bore, 0.087, 0.0);
        CHECK(still(h.at()));
        h.rig.host->tick(60);
        CHECK(!h.at().held && h.at().scale != at.scale);
        return 0;
    }

    // By the mouse, your own engine and a listed one: 86.0 x 86.0 with Shift, each drag one step, Escape none, and the driver's
    // keys never taken. Fails under: Shift not passed on; a drag of several steps; a listed engine turned into your own.
    VIEW_TEST(testEngineEditDrag, "engine.edit.drag")
    {
        for (const bool own : { true, false })
        {
            const std::string tag = own ? "own" : "listed";
            Hand h(own);
            h.rig.doc.beginGesture();
            en::writeSize(h.rig.doc, 0.0833, 0.0842);
            h.rig.doc.endGesture();
            h.rig.host->tick(3);
            const int steps = h.rig.doc.steps();
            const float perMm = static_cast<float>(h.at().scale * 1e-3);
            // the pointer over the drawing lights the section; over a grip it is the handle's
            h.rig.host->move(h.at().centreX, h.at().tdcY + 12.0f);
            CHECK(h.rig.demo.selection.hovered() == "engine.bore");
            h.rig.host->move(h.grip(kBore).x, h.grip(kBore).y);
            CHECK_MSG(h.rig.demo.selection.hovered().empty(), tag + ": the section looks hovered under a handle");
            h.take(kBore, 10.0f * 2.7f * 0.5f * perMm, 0.0f, true);
            CHECK_MSG(!h.set().takesAllKeys(), tag + ": a drag took the driver's keys");
            h.letGo();
            CHECK_MSG(!h.set().takesAllKeys(), tag + ": a drag left the driver without the keys");
            CHECK_NEAR(h.size().bore, 0.086, 0.0);
            CHECK_NEAR(h.size().stroke, 0.0842, 0.0);
            h.take(kStroke, 0.0f, 10.0f * 1.8f * static_cast<float>(h.at().scale * 1e-3), true);
            h.letGo();
            CHECK_NEAR(h.size().bore, 0.086, 0.0);
            CHECK_NEAR(h.size().stroke, 0.086, 0.0);
            CHECK_MSG(h.rig.doc.steps() == steps + 2, tag + ": " + std::to_string(h.rig.doc.steps() - steps) + " steps");
            CHECK((h.rig.get("engine.custom") >= 0.5) == own);
            if (!own)
                CHECK(h.rig.get("engine.bore") == 0.0 && h.rig.get("engine.boreStroke") == 1.0);
            // Escape: as it was, no step, and what was undone can still be done again
            h.rig.doc.undo();
            h.rig.host->tick(3);
            const std::uint64_t scale = static_cast<std::uint64_t>(std::llround(h.at().scale * 1e6));
            h.take(kStroke, 0.0f, 30.0f);
            CHECK(h.size().stroke > 0.0842);
            PRESS_KEYS(*h.rig.host, "escape");
            h.rig.host->tick(3);
            CHECK_NEAR(h.size().stroke, 0.0842, 0.0);
            CHECK(!h.at().held && static_cast<std::uint64_t>(std::llround(h.at().scale * 1e6)) == scale);
            h.letGo();
            CHECK(h.rig.doc.steps() == steps + 1 && h.rig.doc.canRedo() && h.rig.doc.depth() == 0);
            h.rig.doc.redo();
            CHECK_NEAR(h.size().stroke, 0.086, 0.0);
            // a press on a handle selects the section, whose fields the column shows (the card stays shut: edit.frame)
            CHECK_MSG(h.rig.demo.selection.path() == "engine.bore", h.rig.demo.selection.path());
        }
        // a listed engine's rod is the simulator's: its number is there, dim, and nothing takes it
        Hand h(false);
        const std::uint64_t rev = h.rig.doc.revision();
        CHECK(h.set().gripRect(kRod).isEmpty() && h.derived(kRod) && h.set().numberText(kRod) == "137.4 mm");
        const funkgui::Rect n = h.set().numberRect(kRod);
        h.rig.host->move(n.centreX(), n.centreY());
        h.rig.host->tick(90);
        CHECK_MSG(h.rig.ws->tooltip().shown() && h.rig.ws->tooltip().text().find("your own engine") != std::string::npos, "nothing says why");
        h.rig.demo.selection.select("");
        h.rig.host->drag(h.at().centreX, h.at().crankY, h.at().centreX, h.at().crankY + 40.0f);
        CHECK(h.rig.doc.revision() == rev);
        CHECK(h.rig.demo.selection.path() == "engine.bore");   // the drawing's press, as today
        return 0;
    }

    // Typed: at the handle, in the unit shown or another, the two together; refused in words, nothing written.
    VIEW_TEST(testEngineEditType, "engine.edit.type")
    {
        for (const bool own : { true, false })
        {
            Hand h(own);
            const auto type = [&](int k, const char* text) {
                h.rig.host->click(h.grip(k).x, h.grip(k).y);   // a press that does not move
                CHECK(h.set().typing() && h.set().takesAllKeys());
                TYPE_TEXT(*h.rig.host, text);
                h.rig.host->tick(3);
            };
            type(kBore, "87mm x 84\n");
            CHECK_NEAR(h.size().bore, 0.087, 0.0);
            CHECK_NEAR(h.size().stroke, 0.084, 0.0);
            const int steps = h.rig.doc.steps();
            type(kBore, "86 x 86\n");
            CHECK_NEAR(h.size().bore, 0.086, 0.0);
            CHECK_NEAR(h.size().stroke, 0.086, 0.0);
            CHECK(!h.set().takesAllKeys() || !h.set().typing());
            CHECK(h.rig.doc.steps() == steps + 1);
            type(kStroke, "3.386 in\n");
            CHECK_NEAR(h.size().stroke, 3.386 * 0.0254, 1e-16);
            type(kStroke, "86.0 mm\n");
            CHECK_NEAR(h.size().stroke, 0.086, 0.0);
            // the pair is judged as a pair (0.5 to 2 for a listed one): 103 alone would be over twice 50.5
            type(kBore, "100 x 50.5\n");
            type(kBore, "103 x 52\n");
            CHECK_NEAR(h.size().bore, 0.103, 0.0);
            CHECK_NEAR(h.size().stroke, 0.052, 0.0);
            const std::uint64_t rev = h.rig.doc.revision();
            type(kBore, "20 x 200\n");
            CHECK_MSG(h.set().typing() && h.rig.doc.revision() == rev && h.set().said().find("stroke at least") != std::string::npos, h.set().said());
            PRESS_KEYS(*h.rig.host, "escape");
            type(kStroke, "0\n");
            CHECK_MSG(h.set().typing() && h.rig.doc.revision() == rev && h.set().said().find("Out of range") != std::string::npos, h.set().said());
            PRESS_KEYS(*h.rig.host, "escape");
            // a press elsewhere on the drawing keeps what was typed and gives the keys back
            type(kStroke, "60");
            h.rig.host->click(h.at().centreX, h.at().tdcY + 12.0f);
            CHECK(!h.set().typing() && !h.set().takesAllKeys());
            CHECK_NEAR(h.size().stroke, 0.060, 0.0);
            h.rig.host->tick(3);
            type(kCompression, "11.35\n");
            CHECK_NEAR(h.rig.get("engine.compression"), 11.35, 0.0);
        }
        return 0;
    }

    // The keyboard alone: 86 x 86, steps, each handle in turn, the default, and the driver's keys given back.
    VIEW_TEST(testEngineEditKeys, "engine.edit.keys")
    {
        Hand h(true, FrameSize::smallest);
        en::writeSize(h.rig.doc, 0.0833, 0.0842);
        CHECK(h.tabTo(kBore));
        TYPE_TEXT(*h.rig.host, "86 x 86\n");
        CHECK_NEAR(h.size().bore, 0.086, 0.0);
        CHECK_NEAR(h.size().stroke, 0.086, 0.0);
        PRESS_KEYS(*h.rig.host, "right,right,shift+left");
        CHECK_NEAR(h.size().bore, 0.0879, 0.0);
        PRESS_KEYS(*h.rig.host, "tab,up,shift+up");
        CHECK(h.set().focused() == kStroke);
        CHECK_NEAR(h.size().stroke, 0.0871, 0.0);
        PRESS_KEYS(*h.rig.host, "tab,down");
        CHECK(h.set().focused() == kRod);
        CHECK_NEAR(h.rig.get("engine.rodLength"), 0.142, 0.0);
        PRESS_KEYS(*h.rig.host, "delete");
        CHECK(h.rig.get("engine.rodLength") == 0.0 && h.derived(kRod));
        PRESS_KEYS(*h.rig.host, "tab,up");
        CHECK(h.set().focused() == kCompression);
        CHECK_NEAR(h.rig.get("engine.compression"), 10.1, 1e-12);
        PRESS_KEYS(*h.rig.host, "shift+tab,shift+tab,shift+tab,delete");   // the bore given back to the dials, the stroke with it
        CHECK(h.set().focused() == kBore && en::sizeIn(h.rig.doc) == en::SizeIn::ownUnset && h.derived(kBore) && h.derived(kStroke));
        CHECK_NEAR(h.size().bore, 0.0874126, 1e-6);
        // each of the two shows its own size (the dials' are 87.4 x 83.3)
        CHECK_MSG(h.set().numberText(kBore) == "87.4 mm" && h.set().numberText(kStroke) == "83.3 mm",
                  h.set().numberText(kBore) + " x " + h.set().numberText(kStroke));
        PRESS_KEYS(*h.rig.host, "right");                                  // and taken again: both are stated
        CHECK_NEAR(h.rig.get("engine.bore"), 0.088, 0.0);
        CHECK_NEAR(h.rig.get("engine.stroke"), 0.0832501, 1e-6);
        CHECK(h.set().takesAllKeys());
        PRESS_KEYS(*h.rig.host, "escape");
        CHECK(!h.set().takesAllKeys());
        // a listed engine: Tab goes past the rod; Delete has nothing to give back
        Hand l(false, FrameSize::smallest);
        CHECK(l.tabTo(kStroke));
        const double was = l.size().stroke;
        PRESS_KEYS(*l.rig.host, "delete");
        CHECK(l.size().stroke == was);
        PRESS_KEYS(*l.rig.host, "tab");
        CHECK(l.set().focused() == kCompression);
        return 0;
    }

    // In the application's frame, as `--pilot engine` makes it: a drag opens no card over the drawing and leaves the driver the
    // keys, in it and after it; the column edits the same value; a handle reached by Tab has the arrows until Escape.
    VIEW_TEST(testEngineEditFrame, "engine.edit.frame")
    {
        tee::ui::DemoRig demo;
        std::string why;
        tee::ui::FrameServices services;
        services.app = demo.app;
        services.undo = [&demo] { demo.doc.undo(); };
        services.redo = [&demo] { demo.doc.redo(); };
        tee::ui::AppFrame frame(demo.doc, demo.units, demo.engine, std::move(services), &demo.engine, &demo.engine,
                                tee::ui::slotsWithPilots({ "engine" }, why), 1100, 700);
        CHECK_MSG(why.empty(), why);
        tee::test::GestureWatch watch(frame, demo.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost host(watch, 0, 1.0f);
        tee::test::GestureWatch::End end;
        end.of(watch);
        frame.show(frame.find("engine"));
        host.tick(10);
        tee::ui::Workspace& ws = frame.workspace(frame.find("engine"));
        const tee::ui::HandleSet* set = tee::ui::engineHandles(ws);
        CHECK(set != nullptr);
        if (set == nullptr)
            return 1;
        funkgui::KeyEvent up;
        up.key = funkgui::Key::up;
        const int bore = demo.doc.find("engine.bore");
        const double was = demo.doc.get(bore);
        const int steps = demo.doc.steps();
        const funkgui::Rect g = set->gripRect(kBore);
        host.press(g.centreX(), g.centreY());
        host.moveTo(g.centreX() + 5.0f, g.centreY(), 5);
        host.tick(3);
        CHECK(set->held() == kBore && demo.doc.get(bore) > was);
        CHECK(!frame.keysToText() && !frame.key(up));
        CHECK_MSG(!frame.partCard().isOpen(), "a card over the drawing being dragged");
        CHECK_MSG(frame.inspectorGui(0).find("engine.stroke") != std::string::npos, "the column does not show the cylinder's fields");
        host.release();
        host.tick(5);
        CHECK(!frame.keysToText() && !frame.key(up) && !frame.partCard().isOpen());
        CHECK(demo.doc.steps() == steps + 1);
        // written from elsewhere, the column or the assistant, the stage follows
        demo.doc.set(bore, 0.095);
        host.tick(3);
        CHECK_MSG(set->numberText(kBore) == "95.0 mm", set->numberText(kBore));
        // Tab pressed in a drag does nothing, and Escape after it still takes the drag back: each of the four
        for (const int h : { kBore, kStroke, kRod, kCompression })
        {
            const char* fields[] = { "engine.bore", "engine.stroke", "engine.rod", "engine.compression" };
            const int field = demo.doc.find(fields[h]), before = demo.doc.steps();
            const double from = demo.doc.get(field);
            const funkgui::Rect at = set->gripRect(h);
            host.press(at.centreX(), at.centreY());
            host.moveTo(at.centreX() + 8.0f, at.centreY() + 8.0f, 8);
            CHECK_MSG(set->held() == h && demo.doc.get(field) != from, kHandleNames[h]);
            PRESS_KEYS(host, "tab");
            PRESS_KEYS(host, "escape");
            CHECK_MSG(demo.doc.get(field) == from, std::string(kHandleNames[h]) + ": Escape after a Tab does not take the drag back");
            host.release();
            host.tick(3);
            CHECK_MSG(demo.doc.get(field) == from && demo.doc.steps() == before && !demo.doc.gestureOpen(), kHandleNames[h]);
        }
        // the card opens as today when the drawing itself is pressed
        host.click(tee::ui::engineSection(ws).centreX, tee::ui::engineSection(ws).tdcY + 12.0f);
        host.tick(3);
        CHECK(frame.partCard().isOpen());
        // the section selected already, a handle pressed: the card goes, and none comes back
        const funkgui::Rect g2 = set->gripRect(kStroke);
        host.move(g2.centreX(), g2.centreY());
        host.press(g2.centreX(), g2.centreY());
        host.moveTo(g2.centreX(), g2.centreY() + 5.0f, 5);
        host.tick(3);
        CHECK_MSG(set->held() == kStroke && !frame.partCard().isOpen(), "a card over the drawing being dragged");
        host.release();
        host.tick(3);
        // the wheel over the bore's and the stroke's grip: each notch makes the column's page anew under an open burst. At once
        // and after its rest, undo takes that step back and nothing is left open; with the section selected and with nothing
        for (const char* selected : { "engine.bore", "" })
            for (const int h : { kBore, kStroke })
                for (const int rest : { 0, 60 })
                {
                    demo.selection.select(selected);
                    host.tick(60);
                    const int field = demo.doc.find(h == kBore ? "engine.bore" : "engine.stroke"), before = demo.doc.steps();
                    const double from = demo.doc.get(field);
                    const funkgui::Rect at = set->gripRect(h);
                    const std::string what = std::string(selected) + " " + kHandleNames[h] + " " + std::to_string(rest);
                    host.wheel(at.centreX(), at.centreY(), 1.0f);
                    host.tick(rest);
                    CHECK_MSG(demo.doc.get(field) > from, what + ": no step");
                    CHECK_MSG(rest == 0 || !demo.doc.gestureOpen(), what + ": the burst is left open");
                    PRESS_KEYS(host, "cmd+z");
                    host.tick(1);
                    CHECK_MSG(demo.doc.get(field) == from && demo.doc.steps() == before && !demo.doc.gestureOpen(), what + ": undo");
                }
        // with no pointer at all, in a frame nobody has touched: F6 gives the stage the keys, Tab goes on to the first handle, which
        // has the arrows until Escape
        tee::ui::DemoRig bare;
        tee::ui::FrameServices none;
        none.app = bare.app;
        tee::ui::AppFrame fresh(bare.doc, bare.units, bare.engine, std::move(none), &bare.engine, &bare.engine,
                                tee::ui::slotsWithPilots({ "engine" }, why), 1100, 700);
        tee::test::GestureWatch freshWatch(fresh, bare.doc, TEE_GESTURE_FAIL);
        funkgui::HeadlessHost keys(freshWatch, 0, 1.0f);
        tee::test::GestureWatch::End freshEnd;
        freshEnd.of(freshWatch);
        fresh.show(fresh.find("engine"));
        keys.tick(10);
        const tee::ui::HandleSet* first = tee::ui::engineHandles(fresh.workspace(fresh.find("engine")));
        funkgui::KeyEvent f6;
        f6.key = funkgui::Key::f6;
        CHECK(fresh.key(f6));
        for (int n = 0; n < 40 && !first->takesAllKeys(); ++n)
            PRESS_KEYS(keys, "tab");
        CHECK_MSG(first->takesAllKeys() && first->focused() == kBore && fresh.keysToText(), "F6 and Tab do not reach the bore");
        // out past the last and back in from behind: F6 and Shift+Tab is the last handle, and on back to the first
        for (int n = 0; n < 4; ++n)
            PRESS_KEYS(keys, "tab");
        CHECK(!first->takesAllKeys() && fresh.key(f6));
        for (const int h : { kCompression, kRod, kStroke, kBore })
        {
            PRESS_KEYS(keys, "shift+tab");
            CHECK_MSG(first->takesAllKeys() && first->focused() == h, std::string(kHandleNames[h]) + " is not next, going back");
        }
        PRESS_KEYS(keys, "shift+tab,tab");   // a button before them, and forward again to the first
        CHECK_MSG(first->takesAllKeys() && first->focused() == kBore, "forward again is the bore");
        const double at = bare.doc.get(bore);
        PRESS_KEYS(keys, "right");
        CHECK(bare.doc.get(bore) > at);
        CHECK(fresh.key(up));
        PRESS_KEYS(keys, "escape");
        CHECK(!fresh.keysToText() && !fresh.key(up));
        return 0;
    }

    // Each limit of the plan's row reached by a drag and said; a doubt said, and stopping nothing.
    VIEW_TEST(testEngineEditSaid, "engine.edit.said")
    {
        const auto drag = [](Hand& h, int k, float dx, float dy, const char* word) {
            h.take(k, dx, dy);
            const std::string said = h.set().said();
            CHECK_MSG(said.find(word) != std::string::npos && said.find("stops at") != std::string::npos, std::string(word) + ": " + said);
            const funkgui::Rect g = h.set().gripRect(k), panel = tee::ui::enginePanels(*h.rig.ws)[1];
            CHECK_MSG(h.at().held && !g.isEmpty() && g.x >= panel.x && g.right() <= panel.right() && g.y >= panel.y && g.bottom() <= panel.bottom() - 110.0f,
                      std::string(word) + ": the grip left the drawing's room (the figures are under it), at " + std::to_string(g.centreX()) + ", " + std::to_string(g.centreY()));
        };
        const auto undo = [](Hand& h) {
            h.letGo();
            h.rig.doc.undo();
            h.rig.host->tick(3);
        };
        {
            Hand h(true);
            drag(h, kStroke, 0.0f, 900.0f, "the rod is 1.1 strokes at least");
            CHECK_NEAR(h.size().stroke, 0.143 / 1.1, 1e-12);
            undo(h);
            drag(h, kRod, 0.0f, 900.0f, "the rod is 3 strokes at most");
            golden("engine.edit.held.stop", *h.rig.host);
            undo(h);
            drag(h, kRod, 0.0f, -900.0f, "the rod is 1.1 strokes at least");
            undo(h);
            drag(h, kBore, 900.0f, 0.0f, "the most it takes");   // (the field's own end)
            undo(h);
            drag(h, kBore, -900.0f, 0.0f, "the bore is 0.3 of the stroke at least");
            undo(h);
            drag(h, kCompression, 0.0f, 900.0f, "the most it takes");
            CHECK_NEAR(h.rig.get("engine.compression"), 25.0, 0.0);
            undo(h);
            drag(h, kCompression, 0.0f, -900.0f, "the least it takes");
            undo(h);
            h.rig.set("engine.rodLength", 0.0);
            en::writeSize(h.rig.doc, 0.200, 0.100);
            h.rig.host->tick(3);
            drag(h, kStroke, 0.0f, 900.0f, "a cylinder is 5 L at most");
            CHECK_NEAR(en::sizeOf(h.rig.doc).swept, 5e-3, 1e-12);
            undo(h);
            en::writeSize(h.rig.doc, 0.040, 0.040);
            h.rig.host->tick(3);
            drag(h, kStroke, 0.0f, -900.0f, "a cylinder is 30 cc at least");
            undo(h);
        }
        {
            Hand h(true, FrameSize::smallest);   // where three strokes of rod are longer than the room
            h.rig.set("engine.rodLength", 0.100);
            h.rig.host->tick(3);
            drag(h, kRod, 0.0f, 900.0f, "the rod is 3 strokes at most");
            undo(h);
        }
        {
            Hand h(false);
            drag(h, kBore, 900.0f, 0.0f, "a listed engine's bore is twice its stroke at most");
            undo(h);
            drag(h, kBore, -900.0f, 0.0f, "a listed engine's bore is half its stroke at least");
            undo(h);
        }
        // the doubts: amber, and the hand goes on
        {
            Hand h(true);
            for (int k = kBore; k <= kCompression; ++k)
                CHECK_MSG(h.set().doubted(k).empty(), h.set().doubted(k));
            h.rig.set("engine.rodLength", 0.115);
            h.rig.host->tick(1);
            CHECK_MSG(h.set().doubted(kRod).find("A rod this short") == 0, h.set().doubted(kRod));
            h.rig.set("engine.rodLength", 0.0);
            en::writeSize(h.rig.doc, 0.110, 0.050);
            h.rig.host->tick(1);
            CHECK_MSG(h.set().doubted(kBore).find("under-square") != std::string::npos, h.set().doubted(kBore));
            const double was = h.size().bore;
            h.take(kBore, 5.0f, 0.0f);
            CHECK(h.size().bore > was && h.set().said().empty());
            h.letGo();
        }
        {
            Hand h(false);   // a listed layout's own redline: a longer stroke is a faster piston
            h.rig.set("engine.redlineTrim", 3000.0);
            en::writeSize(h.rig.doc, 0.086, 0.100);
            h.rig.host->tick(1);
            CHECK_MSG(h.set().doubted(kStroke).find("30 m/s") != std::string::npos, h.set().doubted(kStroke));
        }
        return 0;
    }

    // The letters drawn in `ink` whose middle is in `r`, on that host as it stands.
    int lettersIn(funkgui::HeadlessHost& host, const funkgui::Rect& r, funkgui::Col ink)
    {
        const std::uint32_t packed = static_cast<std::uint32_t>(ink.r) | static_cast<std::uint32_t>(ink.g) << 8
                                   | static_cast<std::uint32_t>(ink.b) << 16 | 0xFF000000u;
        int n = 0;
        for (const funkgui::Prim& p : TEE_DRAW(host).prims)
            if (static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text) && p.c0 == packed
                && r.contains({ (p.x0 + p.x1) * 0.5f, (p.y0 + p.y1) * 0.5f }))
                ++n;
        return n;
    }

    // The piston speed in the person's units: 9.0 m/s is 1772 ft/min where road speeds are in mph, number and unit both. Read
    // by the letters of the number (the strong ink) and of the whole figure, which differ in length.
    VIEW_TEST(testEngineEditUnits, "engine.edit.units")
    {
        EditRig rig(tee::ui::makeEnginePilotWorkspace, true, FrameSize::large);
        rig.set("engine.redlineSpeed", 3140.0 / 9.5492966);   // 2 x 86 mm x 3140 / 60
        rig.host->tick(2);
        const funkgui::Rect panel = tee::ui::enginePanels(*rig.ws)[1];
        const float w = (panel.w - 24.0f) * 0.25f;
        const funkgui::Rect at{ panel.x + 12.0f + w * 2.8f, panel.bottom() - 50.0f, w * 1.2f + 12.0f, 30.0f };
        const auto letters = [&](bool strongOnly) {
            const funkgui::Col ink = tee::ui::look::Palette::of(funkgui::Theme::byIndex(0)).value;
            int n = 0;
            for (const funkgui::Prim& p : TEE_DRAW(*rig.host).prims)
                n += static_cast<int>(p.d2[2] + 0.5f) == static_cast<int>(funkgui::PrimKind::text)
                          && at.contains({ (p.x0 + p.x1) * 0.5f, (p.y0 + p.y1) * 0.5f })
                          && (!strongOnly || (p.c0 & 0xFFFFFFu) == (static_cast<std::uint32_t>(ink.r) | static_cast<std::uint32_t>(ink.g) << 8 | static_cast<std::uint32_t>(ink.b) << 16))
                    ? 1 : 0;
            return n;
        };
        CHECK_MSG(letters(true) == 3 && letters(false) == 6, std::to_string(letters(false)) + " letters for 9.0 m/s");
        CHECK(rig.demo.units.choose(Quantity::speed, "mph"));
        rig.host->tick(2);
        CHECK_MSG(letters(true) == 4 && letters(false) == 10, std::to_string(letters(true)) + " of " + std::to_string(letters(false)) + " letters for 1772 ft/min");
        CHECK_MSG(rig.faults().empty(), rig.faults());
        return 0;
    }

    // A golden records shapes and text and no colour, so what an ink says is held here, on graphite and on paper: a figure in
    // doubt is amber, that one and no other, and in the strong ink when it is well; a size the simulator works out is dim and
    // a stated one is not; the section's title takes the accent while it is selected.
    VIEW_TEST(testEngineEditInks, "engine.edit.inks")
    {
        struct State
        {
            const char* what;
            double bore, stroke, rod, limiter;   // the limiter's speed, rpm; 0: the redline of its own pistons
            bool ratio, shortRod, fast;
        };
        const State states[] = {
            { "well", 0.086, 0.086, 0.143, 0.0, false, false, false },
            { "stroke over bore", 0.110, 0.050, 0.100, 0.0, true, false, false },
            { "a short rod", 0.086, 0.086, 0.115, 0.0, false, true, false },
            { "a fast piston", 0.086, 0.086, 0.143, 11000.0, false, false, true },
        };
        for (int theme = 0; theme < 2; ++theme)
        {
            const funkgui::Theme& th = funkgui::Theme::byIndex(theme);
            const tee::ui::look::Palette p = tee::ui::look::Palette::of(th);
            const tee::ui::Look l = tee::ui::Look::of(th);
            for (const State& k : states)
            {
                EditRig rig(tee::ui::makeEnginePilotWorkspace, true, FrameSize::large);
                rig.set("engine.rodLength", k.rod);
                rig.set("engine.redlineSpeed", k.limiter / 9.5492966);
                en::writeSize(rig.doc, k.bore, k.stroke);
                funkgui::HeadlessHost host(*rig.ws, theme, 1.0f);
                host.resize(1600, 1000);
                rig.ws->place(tee::ui::AppFrame::stageFor(1600, 1000));
                host.tick(60);
                // the four figures' numbers, under their labels (EngineWorkspace::drawFigures)
                const funkgui::Rect panel = tee::ui::enginePanels(*rig.ws)[1];
                const float x = panel.x + 12.0f, w = (panel.w - 24.0f) * 0.25f, y = panel.bottom() - 50.0f;
                const funkgui::Rect at[] = { { x, y, w * 1.1f, 30.0f }, { x + w * 1.1f, y, w * 0.85f, 30.0f },
                                             { x + w * 1.95f, y, w * 0.85f, 30.0f }, { x + w * 2.8f, y, w * 1.2f, 30.0f } };
                const bool amber[] = { false, k.ratio, k.shortRod, k.fast };
                const char* names[] = { "size", "bore over stroke", "rod over stroke", "piston speed" };
                for (int i = 0; i < 4; ++i)
                {
                    const std::string tag = std::string("theme ") + std::to_string(theme) + ", " + k.what + ", " + names[i] + ": ";
                    const int warn = lettersIn(host, at[i], p.warning), strong = lettersIn(host, at[i], p.value);
                    CHECK_MSG(amber[i] ? warn == 4 && strong == 0 : warn == 0 && strong == 4,
                              tag + std::to_string(warn) + " letters amber, " + std::to_string(strong) + " strong");
                }
            }
            // a listed engine's rod is dim, its bore is not; your own engine's stated rod is not
            for (const bool own : { true, false })
            {
                EditRig rig(tee::ui::makeEnginePilotWorkspace, own, FrameSize::large);
                funkgui::HeadlessHost host(*rig.ws, theme, 1.0f);
                host.resize(1600, 1000);
                rig.ws->place(tee::ui::AppFrame::stageFor(1600, 1000));
                host.tick(60);
                const tee::ui::HandleSet& set = *tee::ui::engineHandles(*rig.ws);
                const std::string tag = std::string("theme ") + std::to_string(theme) + (own ? ", own" : ", listed");
                const funkgui::Rect rod = set.numberRect(kRod), bore = set.numberRect(kBore);
                CHECK_MSG((lettersIn(host, rod, l.dim) > 0) == !own && (lettersIn(host, rod, l.text) > 0) == own, tag + ": the rod's ink");
                CHECK_MSG(lettersIn(host, bore, l.dim) == 0 && lettersIn(host, bore, l.text) > 0, tag + ": the bore's ink");
                // the title, in the accent while the section is selected
                const funkgui::Rect panel = tee::ui::enginePanels(*rig.ws)[1], title{ panel.x, panel.y, panel.w, 24.0f };
                CHECK_MSG(lettersIn(host, title, p.selected) == 0, tag + ": selected before anything is");
                rig.demo.selection.select("engine.bore");
                host.tick(2);
                CHECK_MSG(lettersIn(host, title, p.selected) > 10, tag + ": the selected section's title");
            }
        }
        return 0;
    }

    // What is read aloud, and what it can do.
    VIEW_TEST(testEngineEditA11y, "engine.edit.a11y")
    {
        for (const bool own : { true, false })
        {
            Hand h(own);
            CHECK_MSG(unnamedControls(*h.rig.host).empty(), unnamedControls(*h.rig.host));
            int found = 0;
            for (const funkgui::A11yItem& it : h.rig.host->accessibility())
                for (int k = kBore; k <= kCompression; ++k)
                    if (it.title == kHandleNames[k] && it.role == funkgui::A11yRole::slider)
                    {
                        ++found;
                        CHECK_MSG(it.value == h.set().numberText(k), it.value + " / " + h.set().numberText(k));
                        CHECK(it.lo <= it.v && it.v <= it.hi && it.step > 0.0);
                        const auto value = [&] {
                            const en::Cylinder c = en::cylinderOf(h.rig.doc, en::layoutOf(h.rig.doc));
                            return k == kBore ? c.bore : k == kStroke ? c.stroke : k == kRod ? c.rod : c.compression;
                        };
                        const double was = value();
                        h.rig.ws->a11yAction(it.id, funkgui::A11yAction::increment, 0.0);
                        CHECK_MSG(value() > was, kHandleNames[k]);
                        h.rig.ws->a11yAction(it.id, funkgui::A11yAction::decrement, 0.0);
                        h.rig.host->tick(60);
                    }
            CHECK_MSG(found == (own ? 4 : 3), std::to_string(found));   // (a listed engine's rod is no slider)
        }
        return 0;
    }

    // The document's numbers as a Spec holds them: floats.
    void asSpec(MemoryDoc& doc)
    {
        for (const char* p : { "engine.displacement", "engine.boreStroke", "engine.bore", "engine.stroke", "engine.rodLength" })
            if (const int i = doc.find(p); i >= 0)
                doc.set(i, static_cast<double>(static_cast<float>(doc.get(i))));
    }

    // Fails under: the size read back without the rounding (0.0860000...); a write of one field alone; the stroke left to
    // drift while the bore is pulled.
    VIEW_TEST(testEngineEditArithmetic, "engine.edit.arithmetic")
    {
        tee::ui::DemoRig demo;
        MemoryDoc doc(specFields(demo.doc));
        const auto set = [&](const char* p, double v) { doc.set(doc.find(p), v); };
        const auto get = [&](const char* p) { return doc.get(doc.find(p)); };
        // every listed piston engine, at whole millimetres, tenths and thousandths of an inch
        int sizes = 0;
        for (int k = 0; k < en::kPresetCount; ++k)
        {
            set("engine.layout", k);
            if (en::presetLayout(k).rotors > 0)
            {
                CHECK(en::sizeIn(doc) == en::SizeIn::none);
                continue;
            }
            CHECK(en::sizeIn(doc) == en::SizeIn::listed);
            for (const auto& [bore, stroke] : { std::pair{ 0.086, 0.086 }, std::pair{ 0.0874, 0.0831 }, std::pair{ 0.067, 0.0425 },
                                                std::pair{ 3.386 * 0.0254, 3.386 * 0.0254 }, std::pair{ 4.0 * 0.0254, 3.48 * 0.0254 } })
            {
                CHECK_MSG(en::refusal(doc, bore, stroke).empty(), en::refusal(doc, bore, stroke));
                en::writeSize(doc, bore, stroke);
                asSpec(doc);
                const en::BoreStroke s = en::sizeNow(doc);
                CHECK_NEAR(s.bore, bore, 1e-15);
                CHECK_NEAR(s.stroke, stroke, 1e-15);
                CHECK_NEAR(en::sizeOf(doc).bore, bore, 1e-8);   // what the simulator makes of the two numbers
                ++sizes;
            }
        }
        CHECK(sizes == 80);
        // 86 x 86 in a four: the two fields, one step, and nothing of your own engine's touched
        set("engine.layout", en::presetByName("Inline 4"));
        set("engine.displacement", 0.0018);
        set("engine.boreStroke", 0.98);
        const int steps = doc.steps();
        doc.beginGesture();
        en::writeSize(doc, 0.086, en::sizeNow(doc).stroke);
        en::writeSize(doc, 0.086, 0.086);
        doc.endGesture();
        CHECK(doc.steps() == steps + 1);
        CHECK_NEAR(get("engine.displacement"), en::kPi * 0.086 * 0.086 * 0.086, 1e-15);
        CHECK(get("engine.boreStroke") == 1.0 && get("engine.bore") == 0.0 && get("engine.stroke") == 0.0 && get("engine.custom") == 0.0);
        doc.undo();
        CHECK(get("engine.displacement") == 0.0018 && get("engine.boreStroke") == 0.98);
        // the wall pulled out and back, 600 moves: the stroke stands and the size comes back
        en::writeSize(doc, 0.086, 0.086);
        asSpec(doc);
        for (int i = 1; i <= 600; ++i)
        {
            en::writeSize(doc, 0.086 + 0.0001 * (i <= 300 ? i : 600 - i), en::sizeNow(doc).stroke);
            asSpec(doc);
            CHECK_NEAR(en::sizeNow(doc).stroke, 0.086, 1e-12);
        }
        CHECK_NEAR(en::sizeNow(doc).bore, 0.086, 1e-12);
        // a size that is no round one is read as worked out, never rounded to a neighbour
        set("engine.displacement", 0.0018);
        set("engine.boreStroke", 0.98);
        CHECK(en::sizeNow(doc).bore == en::sizeOf(doc).bore);
        // your own engine: the fields; unset, both are stated at once; given back, both
        set("engine.custom", 1.0);
        set("engine.cylinders", 4.0);
        CHECK(en::sizeIn(doc) == en::SizeIn::ownUnset);
        const double was = get("engine.displacement");
        en::writeSize(doc, 0.090, en::sizeNow(doc).stroke);
        CHECK(en::sizeIn(doc) == en::SizeIn::own && get("engine.bore") == 0.090 && get("engine.stroke") > 0.0);
        CHECK(get("engine.displacement") == was && get("engine.boreStroke") == 0.98);
        en::clearSize(doc);
        CHECK(get("engine.bore") == 0.0 && get("engine.stroke") == 0.0);
        return 0;
    }

    // Each stop against sizeOf and cylinderOf, which hold a size as the simulator does (sim/engine.fm 451-481): at the stop the
    // engine is the size asked for; a hundredth past it, it is not, or the document refuses the number.
    VIEW_TEST(testEngineEditLimits, "engine.edit.limits")
    {
        tee::ui::DemoRig demo;
        MemoryDoc doc(specFields(demo.doc));
        const auto set = [&](const char* p, double v) { doc.set(doc.find(p), v); };
        const auto taken = [&](double bore, double stroke) {
            const char* fields[] = { "engine.displacement", "engine.boreStroke", "engine.bore", "engine.stroke" };
            double was[4];
            for (int i = 0; i < 4; ++i)
                was[i] = doc.get(doc.find(fields[i]));
            en::writeSize(doc, bore, stroke);
            const en::Cylinder c = en::cylinderOf(doc, en::layoutOf(doc));
            const bool rodStands = !en::rodTaken(doc) || c.rodDerived || std::fabs(c.rod - doc.get(doc.find("engine.rodLength"))) < 1e-7;
            const bool ok = std::fabs(c.bore - bore) < 1e-6 * bore && std::fabs(c.stroke - stroke) < 1e-6 * stroke && rodStands;
            for (int i = 0; i < 4; ++i)
                set(fields[i], was[i]);
            return ok;
        };
        struct Case
        {
            bool own;
            const char* layout;
            double bore, stroke, rod;
            const char *boreLo, *boreHi, *strokeLo, *strokeHi;   // a word of each reason
        };
        const Case cases[] = {
            { false, "Inline 4", 0.086, 0.086, 0.0, "half its stroke", "twice its stroke", "twice its stroke", "half its stroke" },
            { false, "V12", 0.160, 0.115, 0.0, "half its stroke", "displacement is at its most", "twice its stroke", "displacement is at its most" },
            { false, "Single", 0.042, 0.042, 0.0, "displacement is at its least", "twice its stroke", "displacement is at its least", "half its stroke" },
            { false, "Inline 4", 0.040, 0.030, 0.0, "30 cc", "twice its stroke", "30 cc", "half its stroke" },
            { false, "Single", 0.170, 0.170, 0.0, "half its stroke", "5 L", "twice its stroke", "5 L" },
            { true, "Inline 4", 0.086, 0.086, 0.0, "0.3 of the stroke", "widest", "3 strokes", "longest" },
            { true, "Inline 4", 0.086, 0.086, 0.143, "0.3 of the stroke", "widest", "rod is 3", "rod is 1.1" },
            { true, "Inline 4", 0.200, 0.080, 0.0, "0.3 of the stroke", "3 strokes", "3 strokes", "5 L" },
        };
        int n = 0;
        for (const Case& k : cases)
        {
            const std::string tag = "case " + std::to_string(n++) + ": ";
            doc.reset();
            set("engine.layout", en::presetByName(k.layout));
            set("engine.custom", k.own ? 1.0 : 0.0);
            set("engine.cylinders", 4.0);
            set("engine.rodLength", k.rod);
            en::writeSize(doc, k.bore, k.stroke);
            CHECK_MSG(taken(k.bore, k.stroke), tag + "the size it starts at");
            const en::Reach b = en::boreReach(doc), s = en::strokeReach(doc);
            CHECK_MSG(b.lo < k.bore && k.bore < b.hi && s.lo < k.stroke && k.stroke < s.hi, tag + "it starts inside its stops");
            struct Edge
            {
                double bore, stroke, outBore, outStroke;
                std::string why;
                const char* word;
            };
            const Edge edges[] = { { b.lo, k.stroke, b.lo * 0.99, k.stroke, b.loWhy, k.boreLo },
                                   { b.hi, k.stroke, b.hi * 1.01, k.stroke, b.hiWhy, k.boreHi },
                                   { k.bore, s.lo, k.bore, s.lo * 0.99, s.loWhy, k.strokeLo },
                                   { k.bore, s.hi, k.bore, s.hi * 1.01, s.hiWhy, k.strokeHi } };
            for (int e = 0; e < 4; ++e)
            {
                const Edge& x = edges[e];
                const std::string at = tag + "stop " + std::to_string(e) + " at " + std::to_string(x.bore * 1e3) + " x "
                                     + std::to_string(x.stroke * 1e3) + " (" + x.why + ")";
                CHECK_MSG(x.why.find(x.word) != std::string::npos, at);
                CHECK_MSG(taken(x.bore, x.stroke), at + ": the simulator would hold it already");
                CHECK_MSG(!taken(x.outBore, x.outStroke), at + ": the simulator takes more");
                CHECK_MSG(en::refusal(doc, x.bore, x.stroke).empty(), at + ": " + en::refusal(doc, x.bore, x.stroke));
                CHECK_MSG(en::refusal(doc, x.outBore, x.outStroke) == x.why, at + ": " + en::refusal(doc, x.outBore, x.outStroke));
            }
        }
        // a pair is judged as a pair: from 100 x 50.5, 103 x 52 is an engine though 103 with the old stroke is none
        doc.reset();
        en::writeSize(doc, 0.100, 0.0505);
        CHECK(en::boreReach(doc).hi < 0.103 && en::refusal(doc, 0.103, 0.052).empty());
        // the rod: 1.1 to 3 strokes on an engine of your own; a listed engine's is not read by the simulator
        CHECK(!en::rodTaken(doc));
        set("engine.custom", 1.0);
        en::writeSize(doc, 0.086, 0.086);
        CHECK(en::rodTaken(doc));
        CHECK_NEAR(en::rodReach(doc).lo, 1.1 * 0.086, 1e-12);
        CHECK_NEAR(en::rodReach(doc).hi, 3.0 * 0.086, 1e-12);
        for (const double rod : { 1.1 * 0.086, 3.0 * 0.086 })
        {
            set("engine.rodLength", rod);
            CHECK_NEAR(en::cylinderOf(doc, en::layoutOf(doc)).rod, rod, 1e-9);
        }
        return 0;
    }

    // Your own engine's redline follows its stroke (25 m/s of piston) until it has one of its own. Fails under: the speed at
    // the redline telemetry has, which is the engine's before the change; the size taken back out of the volume by a cube root.
    VIEW_TEST(testEngineEditFigures, "engine.edit.figures")
    {
        tee::ui::DemoRig demo;
        MemoryDoc doc(specFields(demo.doc));
        const auto set = [&](const char* p, double v) { doc.set(doc.find(p), v); };
        const auto speed = [](const tee::ui::FieldDoc& of) {   // telemetry still at 7000 rpm
            return en::derive(en::layoutOf(of), en::cylinderOf(of, en::layoutOf(of)), en::runsTo(of, 7000.0 * en::kPi / 30.0)).pistonSpeed;
        };
        set("engine.layout", en::presetByName("Inline 4"));
        en::writeSize(doc, 0.086, 0.086);
        CHECK_NEAR(speed(doc), 2.0 * 0.086 * en::revLimitOf(doc).rpm / 60.0, 1e-6);
        set("engine.custom", 1.0);
        set("engine.cylinders", 4.0);
        for (const double stroke : { 0.070, 0.086, 0.100 })
        {
            en::writeSize(doc, 0.086, stroke);
            CHECK_NEAR(speed(doc), 25.0, 0.01);
        }
        // A stated size is itself, to the last bit, on every machine: 96 mm makes 7812.5 rpm, printed 7812 or 7813 by that bit.
        for (int mm = 60; mm <= 120; ++mm)
        {
            const double stroke = mm / 1000.0;
            en::writeSize(doc, 0.086, stroke);
            const en::EngineSize z = en::sizeOf(doc);
            CHECK_MSG(z.bore == 0.086 && z.stroke == stroke, std::to_string(mm) + " mm of stroke came back another");
        }
        CHECK_NEAR(speed(demo.doc), 2.0 * 0.0884 * 7000.0 / 60.0, 1e-6);   // a stand-in: the fallback
        return 0;
    }

    // A document that counts how often its revision is asked: the build's is a hash of all it holds.
    class CountingDoc final : public tee::ui::FieldDoc
    {
    public:
        explicit CountingDoc(MemoryDoc& d) : d_(d) {}
        mutable int asked = 0;
        int count() const override { return d_.count(); }
        const FieldInfo& info(int i) const override { return d_.info(i); }
        double get(int i) const override { return d_.get(i); }
        void set(int i, double si) override { d_.set(i, si); }
        tee::ui::Curve16 curve(int i) const override { return d_.curve(i); }
        void setCurve(int i, const tee::ui::Curve16& c) override { d_.setCurve(i, c); }
        tee::ui::Map16 map(int i) const override { return d_.map(i); }
        void setMap(int i, const tee::ui::Map16& m) override { d_.setMap(i, m); }
        void beginGesture() override { d_.beginGesture(); }
        void endGesture() override { d_.endGesture(); }
        bool gestureOpen() const override { return d_.gestureOpen(); }
        bool abandonGesture() override { return d_.abandonGesture(); }
        std::uint64_t revision() const override { ++asked; return d_.revision(); }
        bool accepts(int i, double si, std::string* why = nullptr) const override
        {
            if (si < 1000.0)
                return d_.accepts(i, si, why);
            if (why != nullptr)
                *why = "too much";
            return false;
        }

    private:
        MemoryDoc& d_;
    };

    // Fails under: any one of the writes, the gesture's end or its taking back not asking again; a value taken that the
    // document refuses.
    VIEW_TEST(testEngineEditFrameDoc, "engine.edit.framedoc")
    {
        tee::ui::DemoRig demo;
        MemoryDoc real(specFields(demo.doc));
        CountingDoc doc(real);
        const en::FrameDoc seen(doc);
        en::FrameDoc writes(doc);
        CHECK(seen.revision() == real.revision() && seen.revision() == real.revision() && doc.asked == 1);
        seen.lookAgain();
        CHECK(seen.revision() == real.revision() && doc.asked == 2);
        const int bore = real.find("engine.bore");
        const auto after = [&](const char* what, const auto& act) {
            (void)writes.revision();
            doc.asked = 0;
            act();
            CHECK_MSG(writes.revision() == real.revision() && doc.asked == 1, std::string(what) + ": " + std::to_string(doc.asked) + " asked");
        };
        after("a write", [&] { writes.set(bore, 0.091); });
        writes.beginGesture();
        writes.set(bore, 0.095);
        after("a gesture taken back", [&] { CHECK(writes.abandonGesture()); });
        CHECK_NEAR(real.get(bore), 0.091, 1e-12);
        writes.set(bore, 0.097);
        after("a gesture's end", [&] { writes.endGesture(); });
        CHECK(!real.gestureOpen());
        std::string why;
        CHECK(writes.accepts(bore, 0.09, &why) && why.empty());
        CHECK_MSG(!writes.accepts(bore, 2000.0, &why) && why == "too much", "a refusal of the document's own: " + why);
        return 0;
    }

    // Fails under: a look at the model that asks the document itself; a frame that does not ask again; a write of a handle's
    // own seen a frame late. (That the stage's document outlives its handles is held by reading alone: gone first, it is
    // memory that still answers.)
    VIEW_TEST(testEngineEditAsks, "engine.edit.asks")
    {
        for (const bool pilot : { false, true })
        {
            tee::ui::DemoRig demo;
            MemoryDoc real(specFields(demo.doc));
            const auto set = [&](const char* p, double v) { real.set(real.find(p), v); };
            set("engine.custom", 1.0);
            set("engine.cylinders", 4.0);
            set("engine.bore", 0.086);
            set("engine.stroke", 0.086);
            CountingDoc doc(real);
            tee::ui::WorkspaceContext ctx{ doc, demo.engine, demo.engine, demo.engine, demo.units, demo.selection, demo.app };
            auto ws = pilot ? tee::ui::makeEnginePilotWorkspace(ctx) : tee::ui::makeEngineWorkspace(ctx);
            const std::string tag = pilot ? "the pilot: " : "today: ";
            {
                funkgui::HeadlessHost host(*ws, 0, 1.0f);
                host.resize(1600, 1000);
                ws->place(tee::ui::AppFrame::stageFor(1600, 1000));
                host.tick(10);
                const funkgui::Rect section = tee::ui::enginePanels(*ws)[1];
                // at rest, the pointer over the drawing: once a frame; drawn at each frame, twice
                for (const int each : { 1, 2 })
                {
                    doc.asked = 0;
                    for (int i = 0; i < 40; ++i)
                    {
                        host.tick(1);
                        (void)ws->drawKey();
                        if (const tee::ui::HandleSet* handles = tee::ui::engineHandles(*ws))
                            (void)handles->drawKey();   // (the frame asks each of the stage's items for its own)
                        host.move(section.centreX() + static_cast<float>(i), section.centreY());
                        if (each == 2)
                            (void)TEE_DRAW(host);
                    }
                    CHECK_MSG(doc.asked >= 40 && doc.asked <= 40 * each, tag + std::to_string(doc.asked) + " asked in 40 frames, " + (each == 2 ? "drawn" : "at rest"));
                }
                // another writer's change is in the very next drawing, with no frame between
                const std::uint64_t before = funkgui::fingerprint(TEE_DRAW(host)).text;
                set("engine.bore", 0.093);
                CHECK_MSG(funkgui::fingerprint(TEE_DRAW(host)).text != before, tag + "a drawing of what was");
                // and in the key the frame goes by, from the next step on
                const std::uint64_t key = ws->drawKey(), text = funkgui::fingerprint(TEE_DRAW(host)).text;
                set("engine.bore", 0.099);
                host.tick(1);
                CHECK_MSG(ws->drawKey() != key && funkgui::fingerprint(TEE_DRAW(host)).text != text, tag + "a change from outside is not drawn");
                if (!pilot)
                    continue;
                // in a drag: the same, and once for each write; and each write is seen at once
                const tee::ui::HandleSet& handles = *tee::ui::engineHandles(*ws);
                const funkgui::Rect g = handles.gripRect(kBore);
                const int bore = real.find("engine.bore");
                host.press(g.centreX(), g.centreY());
                doc.asked = 0;
                int writes = 0;
                for (int i = 1; i <= 20; ++i)
                {
                    const double was = real.get(bore);
                    const std::uint64_t keyWas = ws->drawKey();
                    host.moveTo(g.centreX() + 3.0f * static_cast<float>(i), g.centreY());
                    if (real.get(bore) != was)
                    {
                        ++writes;
                        CHECK_MSG(ws->drawKey() != keyWas, tag + "a handle's own write is not seen until the next frame");
                    }
                    host.tick(1);
                    (void)TEE_DRAW(host);
                }
                CHECK_MSG(writes > 5 && doc.asked <= 2 * 20 + 2 * writes, tag + std::to_string(doc.asked) + " asked in 20 frames of a drag, " + std::to_string(writes) + " writes");
                CHECK(real.gestureOpen());
            }
            // the stage goes with the bore in hand: the handle closes its gesture, on a document that is still there
            ws.reset();
            CHECK_MSG(!real.gestureOpen(), "left open");
        }
        return 0;
    }
}
