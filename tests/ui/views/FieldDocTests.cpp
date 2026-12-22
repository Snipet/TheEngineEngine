// tests/ui/views/FieldDocTests.cpp: the interface's document (ui/kit/bind/Fields.h) on its own: a gesture taken back
// (IE-1). Here, and not in BindTests.inc, because a case under views/ is registered by its own line.
#include "ViewKit.h"

#include "MockSpec.h"

namespace
{
    using namespace tee::test::views;

    // A gesture taken back (FieldDoc::abandonGesture, gestureOpen; IE-1): MemoryDoc keeps tee::Build::abandonGesture's
    // contract (host/include/tee/Build.h; build.gesture holds BuildDoc to the same). Read through the interface.
    VIEW_TEST(testAbandonGesture, "fielddoc.abandon")
    {
        tee::ui::MemoryDoc mem(tee::test::mockFields());
        tee::ui::FieldDoc& doc = mem;
        const int level = doc.find("boost.level"), fly = doc.find("engine.flywheel");
        const double fly0 = doc.get(fly);
        doc.set(level, 90e3);
        doc.set(level, 100e3);
        mem.undo();                                       // the redo stack before every gesture below: the 100 kPa
        const int steps = mem.steps();
        const auto asBefore = [&](const char* where) {
            CHECK_MSG(doc.get(level) == 90e3 && doc.get(fly) == fly0, where);
            CHECK_MSG(mem.steps() == steps && mem.canRedo(), where);
        };
        CHECK(!doc.gestureOpen());

        // Open: all of it back, its table writes too; it stays open until its end, which makes no step.
        const int curve = [&] {
            for (int i = 0; i < doc.count(); ++i)
                if (doc.info(i).kind == tee::ui::FieldKind::curve)
                    return i;
            return -1;
        }();
        CHECK(curve >= 0);
        const tee::ui::Curve16 curve0 = doc.curve(curve);
        tee::ui::Curve16 bent = curve0;
        bent.y[2] = doc.info(curve).max;
        const std::uint64_t rev = doc.revision();
        doc.beginGesture();
        CHECK(doc.gestureOpen());
        doc.set(level, 120e3);
        doc.set(fly, 0.5);
        doc.setCurve(curve, bent);
        CHECK(!(doc.curve(curve) == curve0));
        const std::uint64_t moved = doc.revision();
        CHECK(moved != rev);
        CHECK(doc.abandonGesture());
        CHECK_MSG(doc.revision() != moved, "the values went back and the revision did not say so");
        CHECK(doc.curve(curve) == curve0);
        CHECK(doc.gestureOpen());
        asBefore("abandoned while open");
        doc.endGesture();
        CHECK(!doc.gestureOpen());
        asBefore("its end makes no step");
        CHECK(!doc.abandonGesture());                     // it made no step to take back
        mem.redo();
        CHECK(doc.get(level) == 100e3);                   // the person's own redo, never the abandoned drag
        mem.undo();

        // Just ended: its step off the undo stack, the redo before it back; once only.
        doc.beginGesture();
        doc.set(level, 120e3);
        doc.endGesture();
        CHECK(mem.steps() == steps + 1 && !mem.canRedo());
        CHECK(doc.abandonGesture());
        asBefore("abandoned just after its end");
        CHECK(!doc.abandonGesture());
        asBefore("a second abandon takes nothing");

        // Nested: an inner abandon takes the outer's changes too; what follows is a step of its own.
        doc.beginGesture();
        doc.set(level, 120e3);
        doc.beginGesture();
        doc.set(fly, 0.5);
        CHECK(doc.abandonGesture());
        doc.endGesture();
        CHECK(doc.gestureOpen());
        asBefore("the inner abandon");
        doc.set(fly, 0.6);
        doc.endGesture();
        CHECK(mem.steps() == steps + 1 && !mem.canRedo());
        mem.undo();
        CHECK(doc.get(fly) == fly0 && doc.get(level) == 90e3 && mem.steps() == steps);

        // An empty gesture abandoned: true (one was open), nothing moved.
        doc.beginGesture();
        CHECK(doc.abandonGesture());
        doc.endGesture();
        CHECK(doc.get(level) == 90e3 && mem.steps() == steps && mem.canRedo());

        // Followed by anything else, it is undo's: a write of its own, an undo and its redo, a new gesture.
        const auto drag = [&](double v) {
            doc.beginGesture();
            doc.set(level, v);
            doc.endGesture();
        };
        drag(120e3);
        doc.set(fly, 0.5);
        CHECK_MSG(!doc.abandonGesture() && doc.get(level) == 120e3 && doc.get(fly) == 0.5, "after a write outside a gesture");
        drag(130e3);
        mem.undo();
        mem.redo();
        CHECK_MSG(!doc.abandonGesture() && doc.get(level) == 130e3, "after an undo and its redo");
        drag(140e3);
        doc.beginGesture();
        doc.endGesture();
        CHECK_MSG(!doc.abandonGesture() && doc.get(level) == 140e3, "after another gesture, an empty one");
        return 0;
    }

    // What makes a gesture no longer "just ended", each ALONE (in a row one hides the other: the reviewer's finding), and
    // the edges. Each on a fresh document: two steps of boost made, the second undone, so there is a step and a redo below.
    // (A redo alone cannot follow a gesture that made a step: the step dropped the redo stack.)
    VIEW_TEST(testAbandonAfter, "fielddoc.abandon.after")
    {
        struct Doc
        {
            tee::ui::MemoryDoc mem{ tee::test::mockFields() };
            int level = mem.find("boost.level"), fly = mem.find("engine.flywheel");
            Doc()
            {
                mem.set(level, 90e3);
                mem.set(level, 100e3);
                mem.undo();
            }
            void drag(double v)
            {
                mem.beginGesture();
                mem.set(level, v);
                mem.endGesture();
            }
        };
        {   // nothing ever done
            tee::ui::MemoryDoc fresh(tee::test::mockFields());
            const std::uint64_t rev = fresh.revision();
            CHECK(!fresh.abandonGesture() && fresh.revision() == rev && !fresh.canUndo() && !fresh.canRedo());
            fresh.endGesture();   // one that no beginGesture owes
            CHECK(!fresh.gestureOpen() && !fresh.abandonGesture());
        }
        {   // steps made outside a gesture, a number's and each table's
            Doc d;
            CHECK(!d.mem.abandonGesture() && d.mem.get(d.level) == 90e3 && d.mem.steps() == 1);
            for (int i = 0; i < d.mem.count(); ++i)
            {
                const tee::ui::FieldInfo& f = d.mem.info(i);
                if (!f.table())
                    continue;
                const int steps = d.mem.steps();
                if (f.kind == tee::ui::FieldKind::curve)
                {
                    tee::ui::Curve16 c = d.mem.curve(i);
                    c.y[1] = c.y[1] == f.max ? f.min : f.max;
                    d.mem.setCurve(i, c);
                }
                else
                {
                    tee::ui::Map16 m = d.mem.map(i);
                    m.z[1][1] = m.z[1][1] == f.max ? f.min : f.max;
                    d.mem.setMap(i, m);
                }
                CHECK_MSG(d.mem.steps() == steps + 1 && !d.mem.abandonGesture() && d.mem.steps() == steps + 1, f.path);
            }
        }
        {   // an undo alone: the step below it is not the gesture's
            Doc d;
            d.drag(120e3);
            d.mem.undo();
            CHECK_MSG(!d.mem.abandonGesture(), "after an undo alone");
            CHECK(d.mem.get(d.level) == 90e3 && d.mem.steps() == 1 && d.mem.canRedo());
            d.mem.redo();
            CHECK(d.mem.get(d.level) == 120e3 && !d.mem.abandonGesture() && d.mem.get(d.level) == 120e3);
        }
        {   // a write alone
            Doc d;
            d.drag(120e3);
            d.mem.set(d.fly, 0.5);
            CHECK_MSG(!d.mem.abandonGesture() && d.mem.get(d.fly) == 0.5 && d.mem.get(d.level) == 120e3, "after a write alone");
        }
        {   // a second gesture: only its own step is taken back, and the first's redo is not put back with it
            Doc d;
            d.drag(120e3);
            d.drag(130e3);
            const std::uint64_t rev = d.mem.revision();
            CHECK(d.mem.abandonGesture() && d.mem.get(d.level) == 120e3 && d.mem.steps() == 2);
            CHECK_MSG(d.mem.revision() != rev, "a step taken back and the revision did not say so");
            CHECK_MSG(!d.mem.canRedo(), "the first gesture's dropped redo came back with the second's");
            CHECK(!d.mem.abandonGesture() && d.mem.get(d.level) == 120e3);
        }
        {   // an open gesture that holds nothing: nothing moved, the revision too
            Doc d;
            d.mem.beginGesture();
            const std::uint64_t rev = d.mem.revision();
            CHECK(d.mem.abandonGesture() && d.mem.revision() == rev && d.mem.gestureOpen());
            d.mem.endGesture();
            CHECK(d.mem.steps() == 1 && d.mem.canRedo());
        }
        return 0;
    }
}
