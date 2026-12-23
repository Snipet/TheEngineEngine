// tests/ui/build/GestureTests.cpp: a gesture taken back through the application's document (IE-1): BuildDoc's
// gestureOpen and abandonGesture are tee::Build's (host/include/tee/Build.h has the contract; tests/host/BuildTest.cpp
// proves it), reached through FieldDoc as a control on a stage reaches them. fielddoc.abandon (tests/ui/views/FieldDocTests.cpp)
// holds MemoryDoc to the same.
#include "BuildKit.h"

namespace
{
    // An open drag taken back: values, the field's source, the undo and redo steps as they were, the hash (the document's
    // revision) too; the gesture open until its end. A drag just ended: the same, once.
    BUILD_TEST(gestureTest, "build.gesture")
    {
        tee::ui::FieldDoc& doc = *rig.doc;
        tee::Build& build = *rig.build;
        const int idle = doc.find("engine.idleTrim"), comp = doc.find("engine.compression");
        CHECK(idle >= 0 && comp >= 0);
        if (idle < 0 || comp < 0)
            return 0;
        const double comp0 = doc.get(comp);
        const std::string path = "engine.compression";
        const double idle0 = doc.get(idle);
        doc.set(idle, idle0 + 5.0);
        doc.set(idle, idle0 + 10.0);
        CHECK(build.setSource(path, { "the maker's sheet", "published" }));
        build.undo();                       // the source's own step ...
        build.undo();                       // ... and the second idle: both to redo
        build.redo();
        build.redo();
        const double idle1 = doc.get(idle);
        CHECK(idle1 != idle0);
        doc.set(idle, idle0 + 15.0);
        build.undo();                       // the redo stack before the drags: the +15
        const std::uint64_t rev = doc.revision(), step = build.undoStep(), redo = build.redoStep();
        CHECK(step != 0 && redo != 0 && !doc.gestureOpen());
        const auto asBefore = [&](const std::string& where) {
            CHECK_MSG(doc.get(comp) == comp0 && doc.get(idle) == idle1, where);
            CHECK_MSG(doc.revision() == rev, where + ": the document's revision is not the one before the drag");
            CHECK_MSG(build.undoStep() == step && build.redoStep() == redo, where + ": the undo or redo steps moved");
            tee::Build::FieldSource s;
            CHECK_MSG(build.source(path, s) && s.confidence == "published", where + ": the field's source is not back");
        };
        const auto drag = [&] {
            doc.beginGesture();
            CHECK(doc.gestureOpen());
            for (int i = 1; i <= 10; ++i)
                doc.set(comp, comp0 + 0.1 * i);
            CHECK(doc.get(comp) != comp0);
        };
        drag();
        CHECK(doc.abandonGesture());
        CHECK_MSG(doc.gestureOpen(), "taken back, the gesture must stay open until its end");
        asBefore("taken back while open");
        doc.endGesture();
        CHECK(!doc.gestureOpen());
        asBefore("its end");
        drag();
        doc.endGesture();
        CHECK(doc.abandonGesture());
        asBefore("taken back just after its end");
        CHECK(!doc.abandonGesture());
        asBefore("a second time");
        return 0;
    }
}
