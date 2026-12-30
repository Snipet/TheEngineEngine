// tests/host/BuildTest.cpp: the document (card C, section 3): JSON round trips, unknown fields kept, a part loaded
// alone, undo and redo by gesture, the diff, the hash, and what reaches the simulator.
#include "Support.h"
#include "tee/Bake.h"

#include <catch2/catch_test_macros.hpp>

#include <memory>

using namespace tee;
using namespace tee::test;

TEST_CASE("a new build holds every Spec field at its default", "[build]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    CHECK(b.get("spec.engine.idle") == 80.0);
    CHECK(b.get("engine.idle") == 80.0);
    CHECK(b.get("engine.layout") == 1.0);
    CHECK(b.get("engine.starter") == 1.0);
    CHECK(b.get("sound.harmonics", 3) == 0.5);
    CHECK(b.fieldOf("engine.rev") < 0);          // the host's, not the document's
    CHECK(b.fieldOf("tel.engine.speed") < 0);
}

TEST_CASE("a build round-trips through JSON: numbers, choices, switches, arrays, curves, maps", "[build][json]")
{
    const auto sim = standinSim();
    Build a(sim->fields());
    a.name = "Test build";
    a.notes = "for the round trip";
    CHECK(a.set("engine.displacement", 0.0071));
    CHECK(a.setChoice("engine.layout", "V12"));
    CHECK(a.set("engine.starter", 0));
    CHECK(a.set("sound.harmonics", 0.25, 2));
    CHECK(a.setCurve("engine.torqueShape", {0, 300, 600}, {0.6, 1.0, 0.8}));
    CHECK(a.setMap("ecu.spark", {100, 400}, {0, 0.5, 1}, {{0, 0.01, 0.02}, {0.03, 0.04, 0.05}}));

    const std::string text = a.save();
    CHECK(text.find("\"layout\": \"V12\"") != std::string::npos);
    CHECK(text.find("\"starter\": false") != std::string::npos);
    CHECK(text.find("\"rev\"") == std::string::npos);
    CHECK(text.find("\"tap\"") == std::string::npos);   // hidden: not saved

    Build b(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(text, BuildPart::Whole, warnings, error));
    CHECK(warnings.empty());
    CHECK(Build::diff(a, b).empty());
    CHECK(a.hash() == b.hash());
    CHECK(b.name == "Test build");
    CHECK(b.save() == text);
    CHECK(b.get("engine.torqueShape", 16 + 1) == 1.0);   // y[1]
}

TEST_CASE("values are clamped to their ranges, with one warning for a file's", "[build]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    CHECK(b.set("engine.redline", 99999));
    CHECK(b.get("engine.redline") == 1200);
    CHECK(b.set("engine.layout", 1.7));
    CHECK(b.get("engine.layout") == 1);
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(R"({"format": "tee-build", "version": 1, "spec": {"engine": {"idle": 5}}})", BuildPart::Whole, warnings,
                   error));
    CHECK(b.get("engine.idle") == 40);
    REQUIRE(warnings.size() == 1);
    CHECK(warnings[0].find("spec.engine.idle") != std::string::npos);
    CHECK(b.get("engine.redline") == 680);   // a field the file lacks takes its default
}

TEST_CASE("a field the program does not know survives a load and a save, with one warning", "[build][json]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    const char* newer = R"({"format": "tee-build", "version": 1, "name": "from a newer app",
        "spec": {"engine": {"idle": 90, "variableLift": {"stages": 2, "switchAt": 550}},
                 "boost": {"kind": "Twin", "turbo": [{"size": 0.5}, {"size": 0.6}]}}})";
    REQUIRE(b.load(newer, BuildPart::Whole, warnings, error));
    REQUIRE(warnings.size() == 1);
    CHECK(warnings[0].find("5 fields") != std::string::npos);
    CHECK(b.unknown().size() == 5);
    const std::string text = b.save();
    Build c(sim->fields());
    std::vector<std::string> again;
    REQUIRE(c.load(text, BuildPart::Whole, again, error));
    CHECK(c.unknown() == b.unknown());
    CHECK(text.find("\"switchAt\": 550") != std::string::npos);
    CHECK(text.find("\"kind\": \"Twin\"") != std::string::npos);
    CHECK(c.get("engine.idle") == 90);
}

// An unknown field whose own name holds '.', '[' or a backslash (X's find, 10 Dec: dropped, not a word said) is kept as
// any other is: the loader joins the names into dotted paths and could not find such a one again. A path given flat
// ("engine.idle" as one name) is such a field too: no value of the program's, kept and said.
TEST_CASE("an unknown field with a dot, a bracket or a backslash in its name is kept and named as any other",
          "[build][json]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    const char* odd = R"({"format": "tee-build", "version": 1, "name": "odd names",
        "spec": {"engine.idle": 95,
                 "engine": {"idle": 90, "a.b": 1, "x[2]": 2, "[": 3, "back\\slash": 4, "a": {"b": 5},
                            "deep.er": {"in[ner]": [6, 7]}, "rows.": [{"q.r": 8}]}}})";
    REQUIRE(b.load(odd, BuildPart::Whole, warnings, error));
    CHECK(b.get("engine.idle") == 90);   // the field's own, never the flat name's
    REQUIRE(warnings.size() == 1);
    CHECK(warnings[0].find("8 fields this program does not know, kept and written back: ") == 0);
    CHECK(warnings[0].find("spec.engine.a\\.b") != std::string::npos);
    CHECK(warnings[0].find("spec.engine\\.idle") != std::string::npos);
    CHECK(b.unknown().size() == 8);
    const std::string text = b.save();
    CHECK(text.find("\"engine.idle\": 95") != std::string::npos);
    CHECK(text.find("\"a.b\": 1") != std::string::npos);
    CHECK(text.find("\"x[2]\": 2") != std::string::npos);
    CHECK(text.find("\"[\": 3") != std::string::npos);
    CHECK(text.find("\"back\\\\slash\": 4") != std::string::npos);
    CHECK(text.find("\"b\": 5") != std::string::npos);
    CHECK(text.find("\"deep.er\"") != std::string::npos);
    CHECK(text.find("\"in[ner]\"") != std::string::npos);
    CHECK(text.find("\"rows.\"") != std::string::npos);
    CHECK(text.find("\"q.r\": 8") != std::string::npos);
    Build c(sim->fields());
    std::vector<std::string> again;
    REQUIRE(c.load(text, BuildPart::Whole, again, error));
    CHECK(c.unknown() == b.unknown());
    CHECK(c.save() == text);
}

TEST_CASE("a part saved alone and loaded alone touches only its sections", "[build][json]")
{
    const auto sim = standinSim();
    Build a(sim->fields());
    a.set("engine.idle", 100);
    a.set("ecu.limiterCut", 0.1);
    a.set("sound.level", 0.9);
    const std::string engine = a.save(BuildPart::Engine);
    const std::string tune = a.save(BuildPart::Tune);
    CHECK(engine.find("\"part\": \"engine\"") != std::string::npos);
    CHECK(engine.find("limiterCut") == std::string::npos);
    CHECK(tune.find("\"idle\"") == std::string::npos);

    Build b(sim->fields());
    b.set("sound.level", 0.5);
    b.set("ecu.limiterCut", 0.15);
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(engine, BuildPart::Engine, warnings, error));
    CHECK(b.get("engine.idle") == 100);
    CHECK(b.get("ecu.limiterCut") == 0.15);   // the tune untouched
    CHECK(b.get("sound.level") == 0.5);
    CHECK_FALSE(b.load(engine, BuildPart::Tune, warnings, error));   // the engine's file is not the tune's
    REQUIRE(b.load(tune, BuildPart::Tune, warnings, error));
    CHECK(b.get("ecu.limiterCut") == 0.1);
    CHECK(b.get("engine.idle") == 100);
}

TEST_CASE("undo and redo go by gesture", "[build][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    b.beginGesture();
    for (int i = 0; i < 20; ++i)
        b.set("engine.idle", 80 + i);   // a knob dragged
    b.endGesture();
    b.set("engine.redline", 700);
    b.set("engine.redline", 720);
    CHECK(b.get("engine.idle") == 99);
    REQUIRE(b.undo());
    CHECK(b.get("engine.redline") == 700);
    REQUIRE(b.undo());
    CHECK(b.get("engine.redline") == 680);
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == 80);
    CHECK_FALSE(b.canUndo());
    REQUIRE(b.redo());
    CHECK(b.get("engine.idle") == 99);
    b.set("engine.friction", 0.2);   // a new change drops what could be redone
    CHECK_FALSE(b.canRedo());
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(R"({"format": "tee-build", "version": 1, "spec": {}})", BuildPart::Whole, warnings, error));
    CHECK(b.get("engine.idle") == 80);
    REQUIRE(b.undo());   // a load is one step
    CHECK(b.get("engine.idle") == 99);
    CHECK(b.get("engine.friction") == 0.2);
}

// A whole build loaded is another document, and its undo brings the one before back whole: its number, its name, its notes
// and the fields this program does not know, as they were when it was left (the lead, 24 Dec, on VER-S's finding: after
// such an undo the application saved one build over another's file, under the other's name).
TEST_CASE("undo across a load brings back the document: its name, its notes, its unknown fields", "[build][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    const auto load = [&](const char* text, BuildPart part = BuildPart::Whole) { return b.load(text, part, warnings, error); };
    const char* const first = R"({"format": "tee-build", "name": "One", "spec": {"engine": {"idle": 90, "odd": 1}}})";
    const char* const second = R"({"format": "tee-build", "name": "Two", "notes": "of two", "spec": {"engine": {"idle": 95, "even": 2}}})";
    const std::uint64_t start = b.document();
    REQUIRE(load(first));
    const std::uint64_t one = b.document();
    CHECK(one != start);
    b.notes = "typed since";                    // (notes are no step of their own)
    REQUIRE(b.set("engine.redline", 700));
    CHECK(b.document() == one);                 // an edit is the same document
    const std::string left = b.save();
    REQUIRE(load(second));
    const std::uint64_t two = b.document();
    CHECK((two != one && two != start));
    b.notes += ", and more";
    const std::string there = b.save();

    REQUIRE(b.undo());
    CHECK(b.document() == one);
    CHECK(b.name == "One");
    CHECK(b.notes == "typed since");
    CHECK(b.save() == left);                    // the unknown fields with it
    REQUIRE(b.redo());
    CHECK(b.document() == two);
    CHECK(b.save() == there);
    REQUIRE(b.undo());
    REQUIRE(b.undo());                          // the edit
    CHECK(b.document() == one);
    REQUIRE(b.undo());                          // the first load
    CHECK(b.document() == start);
    CHECK(b.name.empty());

    // a copy goes its own way
    REQUIRE(b.redo());
    Build copy = b;
    REQUIRE(copy.undo());
    CHECK((copy.document() == start && b.document() == one));
    REQUIRE(b.undo());
    REQUIRE(b.redo());
    CHECK((b.document() == one && b.name == "One"));

    // a reset is another document; two in one gesture are one step back to the first; a load taken back leaves none of it
    b.beginGesture();
    b.reset();
    REQUIRE(load(second));
    b.endGesture();
    CHECK(b.name == "Two");
    REQUIRE(b.undo());
    CHECK((b.document() == one && b.name == "One"));
    b.beginGesture();
    REQUIRE(load(second));
    REQUIRE(b.abandonGesture());
    b.endGesture();
    CHECK((b.document() == one && b.name == "One"));
    REQUIRE(load(second));
    REQUIRE(b.abandonGesture());                // (the step it just made)
    CHECK((b.document() == one && b.name == "One"));

    // a part is no other document; nor is there a step for a load of what the build already is, though it is another
    REQUIRE(load(R"({"format": "tee-build", "part": "engine", "spec": {"engine": {"idle": 93}}})", BuildPart::Engine));
    CHECK(b.document() == one);
    const std::uint64_t step = b.undoStep();
    const std::string same = b.save();
    REQUIRE(load(same.c_str()));
    CHECK(b.undoStep() == step);
    CHECK(b.document() != one);
}

// The cells of a baked knock-limit table that still knock go where the table goes: into its file and back, across undo, and
// not to another table (VER-E, 24 Dec: the application started again on a build so saved said none).
TEST_CASE("the cells still knocking are kept with their table: a file, a part, undo, another table", "[build][sim][bake]")
{
    std::string error;
    const auto sim = compiled(std::filesystem::path(TEE_SOURCE_DIR) / "sim", {}, error);
    REQUIRE(sim != nullptr);
    std::vector<std::string> warnings;
    Build b(sim->fields());
    const auto bake = [&](Build& to, double key, std::vector<std::vector<bool>> cells) {
        KnockBakeResult r;
        r.speeds = {100.0, 200.0, 300.0};
        r.loads = {0.4, 0.8};
        r.limit = {{0.0, 1.5}, {0.25, 2.0 / 3.0}, {0.0, 0.1}};
        r.stillKnocking = std::move(cells);
        r.key = static_cast<std::int64_t>(key);
        REQUIRE(applyKnockLimit(to, r, error));
    };
    const std::vector<std::vector<bool>> cells = {{false, true}, {false, false}, {true, false}};
    const auto marked = [](const Build& of) {
        std::vector<std::pair<int, int>> out;
        const auto still = of.stillKnocking();
        for (std::size_t i = 0; i < still.size(); ++i)
            for (std::size_t j = 0; j < still[i].size(); ++j)
                if (still[i][j])
                    out.emplace_back(static_cast<int>(i), static_cast<int>(j));
        return out;
    };
    const std::vector<std::pair<int, int>> two = {{0, 1}, {2, 0}};
    CHECK(marked(b).empty());
    CHECK(b.save().find("stillKnocking") == std::string::npos);
    const std::uint64_t before = b.hash();
    bake(b, 1234.0, cells);
    CHECK(marked(b) == two);
    CHECK(b.hash() != before);

    // a file, whole and the tune alone; not the engine's part
    const std::string text = b.save();
    Build read(sim->fields());
    REQUIRE(read.load(text, BuildPart::Whole, warnings, error));
    CHECK(marked(read) == two);
    CHECK(read.save() == text);
    CHECK(read.hash() == b.hash());
    CHECK(b.save(BuildPart::Engine).find("stillKnocking") == std::string::npos);
    Build tuned(sim->fields());
    REQUIRE(tuned.load(b.save(BuildPart::Tune), BuildPart::Tune, warnings, error));
    CHECK(marked(tuned) == two);
    CHECK(warnings.empty());

    // set aside, or a cell of it set by hand: not that table; back again by undo: it is
    REQUIRE(b.set("ecu.maps.knockLimitAuto", 1.0));
    CHECK(marked(b).empty());
    REQUIRE(b.undo());
    CHECK(marked(b) == two);
    REQUIRE(b.setMap("ecu.maps.knockLimit", {100.0, 200.0, 300.0}, {0.4, 0.8}, {{0.0, 1.5}, {0.25, 0.7}, {0.0, 0.1}}));
    CHECK(marked(b).empty());
    REQUIRE(b.undo());
    CHECK(marked(b) == two);
    // another bake of the same table that leaves none; and one never told of
    bake(b, 1234.0, {{false, false}, {false, false}, {false, false}});
    CHECK(marked(b).empty());
    CHECK(b.save().find("stillKnocking") == std::string::npos);

    // a record under another key is another table's; one that is malformed is none, and nothing is lost by it
    std::string other = text;
    const auto at = other.find("\"key\": 1234");
    REQUIRE(at != std::string::npos);
    other.replace(at, 11, "\"key\": 1235");
    Build stranger(sim->fields());
    REQUIRE(stranger.load(other, BuildPart::Whole, warnings, error));
    CHECK(stranger.hash() == read.hash());
    CHECK(marked(stranger).empty());
    for (const char* odd : {"7", "{}", "{\"key\": \"x\", \"cells\": [[0,1]]}", "{\"key\": 1234, \"cells\": [[0], [\"a\", 1], [-1, 2], [99, 99], 3]}"})
    {
        std::string bad = tuned.save();
        const auto from = bad.find("\"stillKnocking\": "), to = bad.find("\"spec\"");
        REQUIRE((from != std::string::npos && to != std::string::npos));
        const std::string rest = from < to ? bad.substr(to) : bad.substr(bad.rfind('}'));
        bad = bad.substr(0, from) + "\"stillKnocking\": " + odd + (from < to ? ", " : "") + rest;
        Build fresh(sim->fields());
        INFO(odd);
        REQUIRE(fresh.load(bad, BuildPart::Tune, warnings, error));
        CHECK(marked(fresh).empty());
        CHECK(fresh.hash() == tuned.hash());
    }
}

// C, 24 Dec: one more table was kept each bake, without end, and each frame of TUNE compares with them all.
TEST_CASE("the still-knocking cells of the last thirty-two tables are kept, and of the open build's always", "[build][sim][bake]")
{
    std::string error;
    const auto sim = compiled(std::filesystem::path(TEE_SOURCE_DIR) / "sim", {}, error);
    REQUIRE(sim != nullptr);
    Build b(sim->fields());
    const auto bake = [&](int key, int cells) {
        KnockBakeResult r;
        r.speeds = {100.0, 200.0, 300.0};
        r.loads = {0.4, 0.8};
        r.limit = {{0.0, 1.5}, {0.25, 0.5}, {0.0, 0.1}};
        r.stillKnocking.assign(3, std::vector<bool>(2, false));
        for (int k = 0; k < cells; ++k)
            r.stillKnocking[static_cast<std::size_t>(k / 2)][static_cast<std::size_t>(k % 2)] = true;
        r.key = key;
        REQUIRE(applyKnockLimit(b, r, error));
    };
    const auto count = [&] {
        int n = 0;
        for (const auto& speed : b.stillKnocking())
            for (const bool cell : speed)
                n += cell ? 1 : 0;
        return n;
    };
    // the build over the table of that key (all else the same), as undo brings one back
    const auto over = [&](int key) { REQUIRE(b.setValuesOutside(b.fieldOf("ecu.maps.knockLimitKey"), {static_cast<double>(key)})); };
    for (int key = 1; key <= 32; ++key)
    {
        bake(key, 1 + key % 5);
        CHECK(count() == 1 + key % 5);
    }
    over(1);
    CHECK(count() == 2);          // thirty-two: the first still
    bake(2, 5);                   // a table there already: told again, and none is dropped for it
    over(1);
    CHECK(count() == 2);
    bake(33, 4);                  // the thirty-third table: the first goes, and it alone
    CHECK(count() == 4);
    over(1);
    CHECK(count() == 0);
    over(3);
    CHECK(count() == 4);
    bake(34, 1);                  // the next is the one told of longest ago: 3, not 2, which was told again
    over(3);
    CHECK(count() == 0);
    over(2);
    CHECK(count() == 5);
}

// A write outside the journal (the calibration bake's tables; the lead's ruling, 30 Nov): no step, redo kept, nothing
// joined to a gesture held open; the owner's edits undone and redone around it. Each case of the journal a bake meets:
// after an edit; between an undo and its redo; while a knob is held; after a batch of the assistant's (one step).
TEST_CASE("a write outside the undo journal is no step, keeps redo and joins no open gesture", "[build][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    const int friction = b.fieldOf("engine.friction");
    REQUIRE(friction >= 0);
    // an edit, then the outside write: undo takes back the edit, the outside value stays
    b.set("engine.redline", 700);
    const std::uint64_t edit = b.undoStep();
    REQUIRE(b.setValuesOutside(friction, {0.3}));
    CHECK(b.get("engine.friction") == 0.3);
    CHECK(b.undoStep() == edit);
    CHECK_FALSE(b.canRedo());
    REQUIRE(b.undo());
    CHECK(b.get("engine.redline") != 700);
    CHECK(b.get("engine.friction") == 0.3);
    CHECK_FALSE(b.canUndo());
    // between the undo and its redo: redo kept, and brings the edit back
    REQUIRE(b.setValuesOutside(friction, {0.25}));
    CHECK(b.canRedo());
    CHECK(b.redoStep() == edit);
    REQUIRE(b.redo());
    CHECK(b.get("engine.redline") == 700);
    CHECK(b.get("engine.friction") == 0.25);
    // a knob held while the outside write lands: the gesture is the knob's alone
    b.beginGesture();
    b.set("engine.idle", 90);
    REQUIRE(b.setValuesOutside(friction, {0.2}));
    b.set("engine.idle", 95);
    b.endGesture();
    const std::uint64_t knob = b.undoStep();
    CHECK(knob != edit);
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == 80);
    CHECK(b.get("engine.friction") == 0.2);
    CHECK(b.undoStep() == edit);
    REQUIRE(b.redo());
    CHECK(b.get("engine.idle") == 95);
    // a batch of the assistant's (one gesture, one step), then the outside write: its card's Undo still on top
    b.beginGesture();
    b.set("engine.idle", 85);
    b.set("engine.redline", 720);
    b.endGesture();
    const std::uint64_t batch = b.undoStep();
    REQUIRE(b.setValuesOutside(friction, {0.15}));
    CHECK(b.undoStep() == batch);
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == 95);
    CHECK(b.get("engine.redline") == 700);
    // a value refused as setValues refuses it (another count, a field out of range)
    CHECK_FALSE(b.setValuesOutside(friction, {0.1, 0.2}));
    CHECK_FALSE(b.setValuesOutside(-1, {0.1}));
}

// abandonGesture (the lead's ask, 21 Dec, on R's proof: a batch that faults part-way and is then undone leaves itself on
// the redo stack, so the owner's Redo puts back a batch never finished): the gesture taken back as if never begun. Its
// values and sources back, no step made or kept, and the redo stack as it was before the gesture began.
TEST_CASE("an abandoned gesture is taken back with no step and no redo of it; the redo before it is kept", "[build][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    const double idle = b.get("engine.idle"), friction = b.get("engine.friction"), redline = b.get("engine.redline");
    Build::FieldSource published{"the maker's sheet", "published"};
    REQUIRE(b.setSource("engine.idle", published));
    b.set("engine.redline", 700);
    b.set("engine.redline", 720);
    REQUIRE(b.undo());                    // the redo stack before every gesture below: the 720
    const std::uint64_t onTop = b.undoStep(), toRedo = b.redoStep();
    REQUIRE(onTop != 0);
    REQUIRE(toRedo != 0);
    const auto unchanged = [&](const char* where)
    {
        INFO(where);
        CHECK(b.get("engine.idle") == idle);
        CHECK(b.get("engine.friction") == friction);
        CHECK(b.get("engine.redline") == 700);
        Build::FieldSource s;
        CHECK(b.source("engine.idle", s));
        CHECK(s.confidence == "published");
        CHECK(b.undoStep() == onTop);
        CHECK(b.redoStep() == toRedo);
    };

    SECTION("an open gesture: all it holds back, the redo before it back, and it stays open until its end")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);   // (a person's edit: removes the field's source in the same step)
        b.set("engine.friction", friction + 0.1);
        CHECK_FALSE(b.canRedo());
        REQUIRE(b.abandonGesture());
        CHECK(b.gestureOpen());
        unchanged("abandoned while open");
        b.endGesture();
        CHECK_FALSE(b.gestureOpen());
        unchanged("its end makes no step");
        REQUIRE(b.redo());                 // the owner's Redo is the 720, never the abandoned batch
        CHECK(b.get("engine.redline") == 720);
        CHECK(b.get("engine.idle") == idle);
    }
    SECTION("a gesture just ended: its step taken off the undo stack, the redo before it back; once only")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.set("engine.friction", friction + 0.1);
        b.endGesture();
        CHECK(b.undoStep() != onTop);
        CHECK_FALSE(b.canRedo());
        REQUIRE(b.abandonGesture());
        unchanged("abandoned just after its end");
        CHECK_FALSE(b.abandonGesture());   // the step below it is not the gesture's
        unchanged("a second abandon takes nothing");
        REQUIRE(b.undo());
        CHECK(b.get("engine.redline") == redline);
    }
    SECTION("a gesture that another action followed is the owner's to undo, not abandoned")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.endGesture();
        b.set("engine.friction", friction + 0.1);   // an edit after it
        CHECK_FALSE(b.abandonGesture());
        CHECK(b.get("engine.idle") == idle + 10);
        CHECK(b.get("engine.friction") == friction + 0.1);
        b.beginGesture();
        b.set("engine.idle", idle + 20);
        b.endGesture();
        REQUIRE(b.undo());
        REQUIRE(b.redo());                          // an undo and its redo after it
        CHECK_FALSE(b.abandonGesture());
        CHECK(b.get("engine.idle") == idle + 20);
        b.beginGesture();
        b.set("engine.idle", idle + 30);
        b.endGesture();
        b.beginGesture();                           // a new gesture, even an empty one, after it
        b.endGesture();
        CHECK_FALSE(b.abandonGesture());
        CHECK(b.get("engine.idle") == idle + 30);
    }
    SECTION("a gesture right after another's end: abandoned open, the redo before IT (none) stays none")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.endGesture();                             // the 720's redo held for this one
        b.beginGesture();
        b.set("engine.friction", friction + 0.1);
        REQUIRE(b.abandonGesture());
        b.endGesture();
        CHECK(b.get("engine.friction") == friction);
        CHECK(b.get("engine.idle") == idle + 10);   // the first gesture's step stays
        CHECK_FALSE(b.canRedo());                   // not the 720: that was the first gesture's to put back
        CHECK(b.undoStep() != onTop);
    }
    SECTION("a nested gesture: an inner abandon takes back the outer's changes too; what follows joins it afresh")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.beginGesture();
        b.set("engine.friction", friction + 0.1);
        REQUIRE(b.abandonGesture());
        unchanged("the inner abandon");
        b.endGesture();
        CHECK(b.gestureOpen());
        unchanged("the inner end");
        b.set("engine.redline", 650);               // the outer goes on: a step of its own at its end, this alone
        b.endGesture();
        CHECK_FALSE(b.gestureOpen());
        CHECK(b.undoStep() != onTop);
        CHECK_FALSE(b.canRedo());                   // (a new edit drops the redo, as any edit does)
        REQUIRE(b.undo());
        CHECK(b.get("engine.redline") == 700);
        CHECK(b.get("engine.idle") == idle);
        CHECK(b.undoStep() == onTop);
    }
    SECTION("a gesture with nothing in it: nothing to put back, the redo stack untouched")
    {
        b.beginGesture();
        REQUIRE(b.abandonGesture());
        b.endGesture();
        unchanged("an empty gesture abandoned");
        b.beginGesture();
        b.endGesture();
        CHECK_FALSE(b.abandonGesture());            // an empty gesture made no step to take back
        unchanged("after an empty gesture's end");
        CHECK_FALSE(b.abandonGesture());            // and with no gesture at all
    }
}

// Undo and redo while a knob is held (IE-1's find, 22 Dec: the interface's own document refuses them, this one did not):
// refused, nothing moved. The step under the drag holds the values the drag set out from, so taking it back in the
// middle left the drag's step going back to a value the document no longer had, and abandonGesture without the redo
// steps it promises back.
TEST_CASE("undo and redo are refused while a gesture is open, and go on after it", "[build][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    b.set("engine.idle", 90);
    const std::uint64_t first = b.undoStep();
    b.set("engine.redline", 700);
    REQUIRE(b.undo());                    // a redo to keep: the 700
    const std::uint64_t toRedo = b.redoStep();
    const double redline = b.get("engine.redline");

    b.beginGesture();                     // the knob pressed, not moved yet
    CHECK_FALSE(b.undo());
    CHECK_FALSE(b.redo());
    CHECK(b.get("engine.idle") == 90);
    CHECK(b.get("engine.redline") == redline);
    CHECK(b.undoStep() == first);
    CHECK(b.redoStep() == toRedo);
    b.set("engine.idle", 95);
    b.beginGesture();                     // a nested one: still open at its end
    CHECK_FALSE(b.undo());
    b.endGesture();
    CHECK_FALSE(b.undo());
    CHECK(b.get("engine.idle") == 95);
    CHECK(b.undoStep() == first);

    SECTION("ended: the drag is one step, from where it set out")
    {
        b.set("engine.idle", 99);
        b.endGesture();
        REQUIRE(b.undo());
        CHECK(b.get("engine.idle") == 90);
        CHECK(b.undoStep() == first);
        REQUIRE(b.undo());
        CHECK(b.get("engine.idle") == 80);
        REQUIRE(b.redo());
        REQUIRE(b.redo());
        CHECK(b.get("engine.idle") == 99);
    }
    SECTION("abandoned: the steps and the redo as they were before it")
    {
        REQUIRE(b.abandonGesture());
        CHECK_FALSE(b.redo());            // (taken back, and still open)
        b.endGesture();
        CHECK(b.get("engine.idle") == 90);
        CHECK(b.undoStep() == first);
        CHECK(b.redoStep() == toRedo);
        REQUIRE(b.redo());
        CHECK(b.get("engine.redline") == 700);
    }
}

// A gesture that goes out and comes back (VER-E's find, 22 Dec: this document made a step that did nothing and dropped the
// redo, where the interface's own made neither): no change, as a write of the same value is none.
TEST_CASE("a gesture that ends where it began is no step, keeps the redo and the field's source", "[build][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    REQUIRE(b.setSource("engine.idle", Build::FieldSource{"the maker's sheet", "published"}));
    b.set("engine.redline", 700);
    b.set("engine.redline", 720);
    REQUIRE(b.undo());                    // a redo to keep: the 720
    const std::uint64_t onTop = b.undoStep(), toRedo = b.redoStep();
    const double idle = b.get("engine.idle"), friction = b.get("engine.friction");
    const std::string saved = b.save();   // the source with it
    const auto unchanged = [&] {
        CHECK_FALSE(b.gestureOpen());
        CHECK(b.save() == saved);
        CHECK(b.undoStep() == onTop);
        CHECK(b.redoStep() == toRedo);
    };
    Build::FieldSource s;

    SECTION("out and back: nothing changed, and nothing to abandon")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        CHECK_FALSE(b.source("engine.idle", s));
        b.set("engine.idle", idle);
        b.endGesture();
        unchanged();
        CHECK_FALSE(b.abandonGesture());
        unchanged();
        REQUIRE(b.redo());
        CHECK(b.get("engine.redline") == 720);
    }
    SECTION("nested: judged at the outermost end")
    {
        b.beginGesture();
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.endGesture();
        CHECK(b.get("engine.idle") == idle + 10);
        b.set("engine.idle", idle);
        b.endGesture();
        unchanged();
    }
    SECTION("two fields, one of them back: a step of the other alone")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.set("engine.friction", friction + 0.1);
        b.set("engine.idle", idle);
        b.endGesture();
        CHECK(b.undoStep() != onTop);
        CHECK_FALSE(b.canRedo());
        REQUIRE(b.source("engine.idle", s));
        CHECK(s.confidence == "published");
        REQUIRE(b.undo());
        CHECK(b.save() == saved);
    }
    SECTION("a tool's source written in it stays, and is a step")
    {
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        b.set("engine.idle", idle);
        REQUIRE(b.setSource("engine.idle", Build::FieldSource{"a fit", "fitted"}));
        b.endGesture();
        REQUIRE(b.source("engine.idle", s));
        CHECK(s.confidence == "fitted");
        CHECK(b.undoStep() != onTop);
        REQUIRE(b.undo());
        CHECK(b.save() == saved);
    }
    SECTION("a file loaded in it that has no source for the field: none, and a step")
    {
        std::vector<std::string> warnings;
        std::string error;
        b.beginGesture();
        b.set("engine.idle", idle + 10);
        REQUIRE(b.load(R"({"format": "tee-build", "version": 1, "part": "engine", "spec": {"engine": {"redline": 700}}})",
                       BuildPart::Engine, warnings, error));
        b.endGesture();
        CHECK(b.get("engine.idle") == idle);
        CHECK_FALSE(b.source("engine.idle", s));
        REQUIRE(b.undo());
        CHECK(b.save() == saved);
    }
    SECTION("an allocation that fails at its end leaves it open, whole, and abandonGesture takes it back")
    {
        if (!tee::test::AllocationCounter::available())
            SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
        b.beginGesture();
        b.set("spec.engine.idle", idle + 10);
        b.set("spec.engine.idle", idle);
        bool threw = false;
        tee::test::AllocationCounter::failThisThreadAfter(1);
        try
        {
            b.endGesture();
        }
        catch (const std::bad_alloc&)
        {
            threw = true;
        }
        tee::test::AllocationCounter::failThisThreadAfter(0);
        REQUIRE(threw);                   // (the source's putting back)
        CHECK(b.gestureOpen());
        REQUIRE(b.abandonGesture());
        b.endGesture();
        unchanged();
    }
}

// Build::change journals first (the lead's ruling, 21 Dec, on VER's note to abandonGesture): an allocation that fails in
// it, wherever it falls, leaves the value, its source, the undo and redo steps and the open gesture as they were.
// Every allocation of one edit made to fail in turn (Alloc.cpp's failThisThreadAfter), outside a gesture and inside.
TEST_CASE("an allocation that fails in an edit leaves the value, its source and the journal untouched", "[build][undo]")
{
    if (!tee::test::AllocationCounter::available())
        SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
    const auto sim = standinSim();
    Build b(sim->fields());
    const double idle = b.get("engine.idle");
    REQUIRE(b.setSource("engine.idle", Build::FieldSource{"the maker's sheet, its page on the idle speed", "published"}));
    b.set("engine.redline", 700);
    for (const bool inGesture : {false, true})
    {
        INFO((inGesture ? "inside a gesture" : "outside a gesture"));
        b.set("engine.redline", 720);
        REQUIRE(b.undo());   // a redo to keep
        const std::uint64_t onTop = b.undoStep(), toRedo = b.redoStep();
        const std::string saved = b.save();
        const auto untouched = [&](long n)
        {
            INFO("the allocation that failed: " << n);
            CHECK(b.get("engine.idle") == idle);
            CHECK(b.save() == saved);   // the source with it
            CHECK(b.undoStep() == onTop);
            CHECK(b.redoStep() == toRedo);
        };
        if (inGesture)
            b.beginGesture();
        int failed = 0;
        bool done = false;
        for (long n = 1; n < 200 && !done; ++n)
        {
            bool threw = false;
            tee::test::AllocationCounter::failThisThreadAfter(n);
            try
            {
                b.set("spec.engine.idle", idle + 10);   // (the full path: fieldOf, noexcept, builds "spec." + a short one)
            }
            catch (const std::bad_alloc&)
            {
                threw = true;
            }
            tee::test::AllocationCounter::failThisThreadAfter(0);
            if (threw)
            {
                ++failed;
                untouched(n);
            }
            else
                done = true;
        }
        REQUIRE(done);
        CHECK(failed > 0);   // the edit allocates: each of its allocations failed once
        CHECK(b.get("engine.idle") == idle + 10);
        if (inGesture)
            b.endGesture();
        CHECK(b.undoStep() != onTop);
        REQUIRE(b.undo());   // the edit that went through is one step, taken back whole, its source with it
        CHECK(b.get("engine.idle") == idle);
        CHECK(b.save() == saved);
        CHECK(b.undoStep() == onTop);
    }
}

// The same with the undo stack full to its room (the lead's break, 21 Dec: with the redo kept above, the stack held one
// step in room for two, so the push allocated nothing and the reserves outside a gesture were held by no line): a new
// build's first edit, outside a gesture (its undo stack, its ids and its step all with no room), and a new gesture's
// first edit (the gesture with none).
TEST_CASE("an allocation that fails in a new build's first edit, or a new gesture's, leaves everything untouched",
          "[build][undo]")
{
    if (!tee::test::AllocationCounter::available())
        SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
    const auto sim = standinSim();
    for (const bool inGesture : {false, true})
    {
        INFO((inGesture ? "a new gesture's first edit" : "a new build's first edit"));
        Build b(sim->fields());
        const double idle = b.get("engine.idle");
        const std::string saved = b.save();
        if (inGesture)
            b.beginGesture();
        int failed = 0;
        bool done = false;
        for (long n = 1; n < 200 && !done; ++n)
        {
            bool threw = false;
            tee::test::AllocationCounter::failThisThreadAfter(n);
            try
            {
                b.set("spec.engine.idle", idle + 10);
            }
            catch (const std::bad_alloc&)
            {
                threw = true;
            }
            tee::test::AllocationCounter::failThisThreadAfter(0);
            if (!threw)
            {
                done = true;
                break;
            }
            ++failed;
            INFO("the allocation that failed: " << n);
            CHECK(b.get("engine.idle") == idle);
            CHECK(b.save() == saved);
            CHECK_FALSE(b.canUndo());
        }
        REQUIRE(done);
        CHECK(failed > 0);
        if (inGesture)
            b.endGesture();
        REQUIRE(b.undo());
        CHECK(b.save() == saved);
        CHECK_FALSE(b.canUndo());
    }
}

// endGesture makes room for its step before it closes the gesture (VER, 21 Dec: it closed the gesture and then pushed
// the step, so a failing allocation there left the value changed, no step, and abandonGesture with nothing to take
// back): the gesture stays open with all it holds, and abandonGesture takes it back.
TEST_CASE("an allocation that fails as a gesture ends leaves it open, and abandonGesture takes it back", "[build][undo]")
{
    if (!tee::test::AllocationCounter::available())
        SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
    const auto sim = standinSim();
    Build b(sim->fields());   // a new build: its undo stack has no room, so the step's room is an allocation
    const double idle = b.get("engine.idle");
    const std::string saved = b.save();
    b.beginGesture();
    b.set("spec.engine.idle", idle + 10);
    bool threw = false;
    tee::test::AllocationCounter::failThisThreadAfter(1);
    try
    {
        b.endGesture();
    }
    catch (const std::bad_alloc&)
    {
        threw = true;
    }
    tee::test::AllocationCounter::failThisThreadAfter(0);
    REQUIRE(threw);
    CHECK(b.gestureOpen());            // still open, all it holds in it
    CHECK(b.get("engine.idle") == idle + 10);
    CHECK_FALSE(b.canUndo());
    REQUIRE(b.abandonGesture());       // a guard's way out
    b.endGesture();
    CHECK_FALSE(b.gestureOpen());
    CHECK(b.save() == saved);
    CHECK_FALSE(b.canUndo());
    CHECK_FALSE(b.canRedo());
    // and the next gesture is its own, nothing of this one in it
    b.beginGesture();
    b.set("spec.engine.redline", 700);
    b.endGesture();
    REQUIRE(b.undo());
    CHECK(b.save() == saved);
}

// Inside a gesture, an edit that joins the gesture's own change of the same field (the merge), or of the same source (a
// tool's entry set in the gesture), likewise: a failing allocation leaves the gesture as it was (VER: not covered).
TEST_CASE("an allocation that fails in an edit joining the gesture's change of its field or source leaves the gesture "
          "as it was",
          "[build][undo]")
{
    if (!tee::test::AllocationCounter::available())
        SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
    const auto sim = standinSim();
    for (const bool sameSource : {false, true})
    {
        INFO((sameSource ? "the same source" : "the same field"));
        Build b(sim->fields());
        const double idle = b.get("engine.idle");
        REQUIRE(b.setSource("engine.idle", Build::FieldSource{"the maker's sheet, its page on the idle speed", "published"}));
        const std::string before = b.save();
        b.beginGesture();
        if (sameSource)
            REQUIRE(b.setSource("engine.idle", Build::FieldSource{"a tool's fit of the idle over many runs", "fitted"}));
        else
            b.set("spec.engine.idle", idle + 5);
        const std::string inGesture = b.save();
        const double held = b.get("engine.idle");
        int failed = 0;
        bool done = false;
        for (long n = 1; n < 200 && !done; ++n)
        {
            bool threw = false;
            tee::test::AllocationCounter::failThisThreadAfter(n);
            try
            {
                b.set("spec.engine.idle", idle + 10);
            }
            catch (const std::bad_alloc&)
            {
                threw = true;
            }
            tee::test::AllocationCounter::failThisThreadAfter(0);
            if (!threw)
            {
                done = true;
                break;
            }
            ++failed;
            INFO("the allocation that failed: " << n);
            CHECK(b.get("engine.idle") == held);
            CHECK(b.save() == inGesture);
        }
        REQUIRE(done);
        CHECK(failed > 0);
        CHECK(b.get("engine.idle") == idle + 10);
        REQUIRE(b.abandonGesture());   // and the gesture still takes back whole, to before it
        b.endGesture();
        CHECK(b.save() == before);
    }
}

// A gesture held by its owner's lifetime (the lead's ruling, 22 Dec, on IE-1's find: a row remade under the wheel's
// burst left its gesture open for good): GestureScope ends it once, by end() or by its own end; gestureDepth() counts
// the open levels; closeAllGestures() ends them all and says how many.
TEST_CASE("a gesture's scope ends it when its owner goes, mid-drag; the depth is counted; closeAllGestures says how many",
          "[build][undo]")
{
    const auto sim = standinSim();
    const auto fresh = [&] { return Build(sim->fields()); };
    SECTION("a row destroyed in the middle of its drag: the gesture ends, one step, taken back whole")
    {
        Build b = fresh();
        const double idle = b.get("engine.idle");
        auto row = std::make_unique<GestureScope>(b.gesture());   // (a row that owns its drag)
        CHECK(b.gestureDepth() == 1);
        CHECK(row->active());
        b.set("engine.idle", idle + 5);
        b.set("engine.idle", idle + 9);
        row.reset();                       // the frame remakes the page under the wheel's burst
        CHECK(b.gestureDepth() == 0);
        CHECK_FALSE(b.gestureOpen());
        CHECK(b.get("engine.idle") == idle + 9);
        REQUIRE(b.undo());                 // undo works: one step, the whole drag
        CHECK(b.get("engine.idle") == idle);
        CHECK_FALSE(b.canUndo());
    }
    SECTION("ended once: end() then the scope's end do nothing more; a moved-from scope ends nothing")
    {
        Build b = fresh();
        b.beginGesture();                  // an outer gesture of a bare caller's, around the scope's
        {
            GestureScope a = b.gesture();
            CHECK(b.gestureDepth() == 2);
            GestureScope c = std::move(a);
            CHECK_FALSE(a.active());
            CHECK(c.active());
            CHECK(b.gestureDepth() == 2);
            c.end();
            CHECK(b.gestureDepth() == 1);
            c.end();
            CHECK(b.gestureDepth() == 1);   // (not the outer's: ended once)
        }
        CHECK(b.gestureDepth() == 1);       // a and c gone: still the outer's alone
        b.endGesture();
        CHECK(b.gestureDepth() == 0);
    }
    SECTION("a scope assigned over an open one ends the old first")
    {
        Build b = fresh();
        GestureScope x = b.gesture();
        x = b.gesture();
        CHECK(b.gestureDepth() == 1);
        x.end();
        CHECK(b.gestureDepth() == 0);
    }
    SECTION("a scope whose gesture was closed over its head ends nothing later, not the next one's (IE-1)")
    {
        Build b = fresh();
        GestureScope old = b.gesture();
        CHECK(b.closeAllGestures() == 1);
        GestureScope next = b.gesture();
        old.end();
        CHECK(b.gestureDepth() == 1);   // the next one's still open
        next.end();
        CHECK(b.gestureDepth() == 0);
    }
    SECTION("outer ended first: the gesture stays open, the inner's; the inner's end ends it, one step")
    {
        Build b = fresh();
        const double idle = b.get("engine.idle");
        GestureScope outer = b.gesture();
        b.set("engine.idle", idle + 50.0);
        GestureScope inner = b.gesture();
        b.set("engine.idle", idle + 100.0);
        outer.end();
        CHECK(b.gestureDepth() == 1);
        CHECK_FALSE(b.undo());          // (still in a gesture: undo refused)
        inner.end();
        CHECK(b.gestureDepth() == 0);
        inner.end();                    // (once only)
        CHECK(b.gestureDepth() == 0);
        REQUIRE(b.undo());
        CHECK(b.get("engine.idle") == idle);   // one step, both moves
    }
    SECTION("a bare gesture ended before a scope begun inside it: the bare end takes its own level, not the scope's (H2)")
    {
        Build b = fresh();
        const double idle = b.get("engine.idle");
        b.beginGesture();
        GestureScope kept = b.gesture();
        b.set("engine.idle", idle + 50.0);
        b.endGesture();
        CHECK(b.gestureDepth() == 1);   // the scope's, still open
        kept.end();
        CHECK(b.gestureDepth() == 0);
        REQUIRE(b.undo());
        CHECK(b.get("engine.idle") == idle);
    }
    SECTION("a bare gesture left open inside a scope that goes: the bare one's level stays, its end ends it")
    {
        Build b = fresh();
        {
            GestureScope g = b.gesture();
            b.beginGesture();
        }
        CHECK(b.gestureDepth() == 1);
        b.endGesture();
        CHECK(b.gestureDepth() == 0);
    }
    SECTION("closeAllGestures: every level ended, one step, how many said; at rest, 0")
    {
        Build b = fresh();
        const double idle = b.get("engine.idle");
        CHECK(b.closeAllGestures() == 0);
        b.beginGesture();
        b.beginGesture();
        b.set("engine.idle", idle + 5);
        b.beginGesture();                  // three begins, no end: a leak
        CHECK(b.gestureDepth() == 3);
        CHECK(b.closeAllGestures() == 3);
        CHECK(b.gestureDepth() == 0);
        REQUIRE(b.undo());
        CHECK(b.get("engine.idle") == idle);
        CHECK_FALSE(b.canUndo());
    }
}

TEST_CASE("a gesture's scope that cannot make its step for memory takes the gesture back whole and closes it",
          "[build][undo]")
{
    if (!tee::test::AllocationCounter::available())
        SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
    const auto sim = standinSim();
    Build b(sim->fields());   // a new build: the step's room is an allocation
    const double idle = b.get("engine.idle");
    const std::string saved = b.save();
    {
        GestureScope g = b.gesture();
        b.set("spec.engine.idle", idle + 10);
        tee::test::AllocationCounter::failThisThreadAfter(1);
        g.end();                           // never throws
        tee::test::AllocationCounter::failThisThreadAfter(0);
    }
    CHECK(b.gestureDepth() == 0);          // no level left open behind it
    CHECK(b.get("engine.idle") == idle);   // taken back whole
    CHECK(b.save() == saved);
    CHECK_FALSE(b.canUndo());
}

TEST_CASE("closeAllGestures that cannot make the step for memory takes the gesture back whole, closes every level, counts "
          "them",
          "[build][undo]")
{
    if (!tee::test::AllocationCounter::available())
        SKIP("the failing operator new is not built here (Windows, ThreadSanitizer)");
    const auto sim = standinSim();
    Build b(sim->fields());   // a new build: the step's room is an allocation
    const double idle = b.get("engine.idle");
    const std::string saved = b.save();
    b.beginGesture();
    b.beginGesture();
    b.set("spec.engine.idle", idle + 10);
    int closed = -1;
    bool threw = false;
    tee::test::AllocationCounter::failThisThreadAfter(1);
    try
    {
        closed = b.closeAllGestures();
    }
    catch (const std::bad_alloc&)
    {
        threw = true;
    }
    tee::test::AllocationCounter::failThisThreadAfter(0);
    CHECK_FALSE(threw);
    CHECK(closed == 2);
    CHECK(b.gestureDepth() == 0);
    CHECK(b.get("engine.idle") == idle);   // taken back whole
    CHECK(b.save() == saved);
    CHECK_FALSE(b.canUndo());
}

TEST_CASE("the diff names what differs; the hash moves with any value and not with the name", "[build]")
{
    const auto sim = standinSim();
    Build a(sim->fields()), b(sim->fields());
    CHECK(a.hash() == b.hash());
    b.name = "another name";
    CHECK(a.hash() == b.hash());
    b.set("sound.harmonics", 0.1, 1);
    b.set("engine.idle", 81);
    const auto d = Build::diff(a, b);
    REQUIRE(d.size() == 2);
    CHECK(d[0].path == "spec.engine.idle");
    CHECK(d[1].path == "spec.sound.harmonics");
    CHECK(a.hash() != b.hash());
}

TEST_CASE("the kept hash is the values' after every way they are written", "[build][hash]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    // asked before and after each write; `fresh`, a document that never kept one, reads the same values from the file
    std::uint64_t before = b.hash();
    const auto check = [&](const char* where, bool moves = true) {
        INFO(where);
        Build fresh(sim->fields());
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(fresh.load(b.save(), BuildPart::Whole, warnings, error));
        REQUIRE(Build::diff(b, fresh).empty());
        CHECK(b.hash() == fresh.hash());
        CHECK((b.hash() != before) == moves);
        before = b.hash();
    };
    b.set("engine.idle", 90);
    check("a value");
    b.set("engine.idle", 90);
    check("the same value again", false);
    b.setCurve("engine.torqueShape", {0, 300}, {0.6, 1.0});
    check("a curve");
    b.setMap("ecu.spark", {100, 400}, {0, 1}, {{0, 0.02}, {0.03, 0.05}});
    check("a map");
    REQUIRE(b.undo());
    check("an undo");
    REQUIRE(b.redo());
    check("a redo");
    REQUIRE(b.setValuesOutside(b.fieldOf("engine.idle"), {95}));
    check("a write outside the journal");
    b.beginGesture();
    b.set("engine.idle", 100);
    check("a write in a gesture");
    REQUIRE(b.abandonGesture());
    check("the gesture abandoned");
    b.endGesture();
    const Build copy = b;
    CHECK(copy.hash() == b.hash());
    b.set("engine.idle", 101);
    CHECK(copy.hash() != b.hash());
    check("a write after a copy was taken");
    b = copy;
    check("the copy put back");
    b.rebind(sim->fields());
    check("bound again: every value kept", false);
    b.reset(BuildPart::Whole);
    check("reset");
}

TEST_CASE("the hash is worked out once a change, however often it is asked", "[build][hash]")
{
    if (!AllocationCounter::available())
        SKIP("allocations are not counted in this build");
    const auto sim = standinSim();
    Build b(sim->fields());
    b.set("engine.idle", 90);
    const std::uint64_t h = b.hash();
    AllocationCounter::countThisThread(true);
    const long before = AllocationCounter::count();
    bool same = true;
    for (int i = 0; i < 1000; ++i)
        same = same && b.hash() == h;
    const long after = AllocationCounter::count();
    AllocationCounter::countThisThread(false);
    CHECK(same);
    CHECK(after == before);        // (working it out makes a text of every value)
}

TEST_CASE("an attached build sends each change, and an undo, to the simulator", "[build][simhost]")
{
    const auto sim = standinSim();
    SimHost host;
    std::string errors;
    REQUIRE(host.attach(sim, offline(), errors));
    Build b(host.fields());
    b.set("engine.idle", 110);   // before attaching: sent with everything when it attaches
    b.attach(&host);
    std::vector<float> l(256), r(256);
    TelemetryFrame t;
    host.process(l.data(), r.data(), 256);
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.idle") == 110);
    b.setCurve("engine.torqueShape", {0, 100}, {0.5, 0.5});
    b.set("engine.idle", 120);
    host.process(l.data(), r.data(), 256);
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.idle") == 120);
    CHECK(tel(host, t, "tel.probe.curveN") == 2);
    b.undo();
    b.undo();
    host.process(l.data(), r.data(), 256);
    REQUIRE(host.telemetry(t));
    CHECK(tel(host, t, "tel.engine.idle") == 110);
    CHECK(tel(host, t, "tel.probe.curveN") == 0);
}

TEST_CASE("the presets list the shipped builds and the user's", "[build][presets]")
{
    const std::filesystem::path root = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "tests" / "presets";
    std::filesystem::remove_all(root);
    std::filesystem::create_directories(root / "shipped");
    std::filesystem::create_directories(root / "user");
    const auto sim = standinSim();
    Build b(sim->fields());
    std::string error;
    REQUIRE(b.saveFile(root / "shipped" / "b.json", BuildPart::Whole, error));
    REQUIRE(b.saveFile(root / "shipped" / "a.json", BuildPart::Whole, error));
    REQUIRE(b.saveFile(root / "user" / "mine.json", BuildPart::Whole, error));
    const auto list = Presets::list(root / "shipped", root / "user");
    REQUIRE(list.size() == 3);
    CHECK(list[0].name == "a");
    CHECK(list[1].name == "b");
    CHECK(list[2].name == "mine");
    CHECK(list[2].user);
}

// Each field's source (docs/handoffs/c-build-sources.md; P's proposal, docs/plan/spec-to-build.md Part 3): a note
// beside the value, outside the Spec, the hash and every key, kept whole as the file states it.
namespace
{
    Build::FieldSource src(const char* source, const char* confidence)
    {
        return {source, confidence};
    }
}

TEST_CASE("a build's sources round-trip whole: each entry as written, none written when there are none", "[build][sources]")
{
    const auto sim = standinSim();
    Build a(sim->fields());
    const std::string bare = a.save();
    CHECK(bare.find("\"sources\"") == std::string::npos);   // none: the file as before
    REQUIRE(a.setSource("engine.idle", src("the maker's sheet", "published")));
    REQUIRE(a.setSource("ecu.spark", src("the class's map", "class")));
    const std::string text = a.save();
    CHECK(text.find("\"sources\"") < text.find("\"spec\""));   // beside the notes, before the spec
    CHECK(text.find("\"sources\"") > text.find("\"notes\""));

    // read back the same; an entry's key this program does not know kept byte for byte
    std::string withMore = text;
    const std::string at = "\"the maker's sheet\"";
    withMore.insert(withMore.find(at) + at.size(), ", \"page\": 12");
    Build b(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(withMore, BuildPart::Whole, warnings, error));
    CHECK(warnings.empty());
    Build::FieldSource s;
    REQUIRE(b.source("engine.idle", s));
    CHECK(s.source == "the maker's sheet");
    CHECK(s.confidence == "published");
    REQUIRE(b.source("ecu.spark", s));
    CHECK(s.confidence == "class");
    CHECK(b.sources().size() == 2);
    CHECK(b.save().find("\"page\": 12") != std::string::npos);
    CHECK(b.sourceNotes().empty());

    // a build loaded over another replaces the whole object; a file without one leaves none
    REQUIRE(b.load(bare, BuildPart::Whole, warnings, error));
    CHECK(b.sources().empty());
    CHECK(b.sourcesText().empty());
}

TEST_CASE("a person's edit of a field removes its source in the same undo step; a tool's write replaces it; the bake's "
          "write outside the journal touches none",
          "[build][sources][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    REQUIRE(b.setSource("engine.idle", src("the maker's sheet", "published")));
    const std::uint64_t sourced = b.undoStep();
    CHECK(sourced != 0);   // a tool's write of an entry alone is a step

    // an edit: the entry goes with it; undo puts both back; redo takes both again
    b.set("engine.idle", 90);
    Build::FieldSource s;
    CHECK_FALSE(b.source("engine.idle", s));
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == 80);
    REQUIRE(b.source("engine.idle", s));
    CHECK(s.source == "the maker's sheet");
    REQUIRE(b.redo());
    CHECK(b.get("engine.idle") == 90);
    CHECK_FALSE(b.source("engine.idle", s));
    REQUIRE(b.undo());

    // a knob dragged: one step, one removal
    b.beginGesture();
    for (int i = 1; i < 10; ++i)
        b.set("engine.idle", 80 + i);
    b.endGesture();
    CHECK_FALSE(b.source("engine.idle", s));
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == 80);
    REQUIRE(b.source("engine.idle", s));
    CHECK(b.undoStep() == sourced);

    // the value already so: nothing changes, the entry stays
    b.set("engine.idle", 80);
    CHECK(b.source("engine.idle", s));
    CHECK(b.undoStep() == sourced);

    // a tool's write (set_fields' gesture: the values, then its entries): one step, its entry in place; undo puts the
    // old value and the old entry back
    b.beginGesture();
    b.set("engine.idle", 95);
    REQUIRE(b.setSource("engine.idle", src("fit_to_targets, 117 hp", "fitted")));
    b.endGesture();
    REQUIRE(b.source("engine.idle", s));
    CHECK(s.confidence == "fitted");
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == 80);
    REQUIRE(b.source("engine.idle", s));
    CHECK(s.confidence == "published");
    CHECK(b.undoStep() == sourced);

    // removeSource is a step of its own, undone
    REQUIRE(b.removeSource("engine.idle"));
    CHECK_FALSE(b.source("engine.idle", s));
    REQUIRE(b.undo());
    CHECK(b.source("engine.idle", s));
    CHECK_FALSE(b.removeSource("engine.redline"));   // none there

    // the bake's write (outside the journal): no entry touched
    REQUIRE(b.setValuesOutside(b.fieldOf("engine.idle"), {85}));
    CHECK(b.source("engine.idle", s));
    CHECK(b.undoStep() == sourced);

    // a confidence outside the list, or no path: refused, nothing written
    CHECK_FALSE(b.setSource("engine.redline", src("a friend", "hearsay")));
    CHECK_FALSE(b.setSource("", src("x", "estimate")));
    CHECK_FALSE(b.source("engine.redline", s));
}

TEST_CASE("a part's file carries its sections' sources; loading one replaces those and keeps the rest", "[build][sources]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    REQUIRE(b.setSources({{"engine.idle", src("sheet", "published")},
                          {"ecu.spark", src("class map", "class")},
                          {"sound.harmonics", src("ear", "estimate")}}));
    const std::string engine = b.save(BuildPart::Engine);
    CHECK(engine.find("\"engine.idle\"") != std::string::npos);
    CHECK(engine.find("\"ecu.spark\"") == std::string::npos);
    CHECK(engine.find("\"sound.harmonics\"") == std::string::npos);
    const std::string tune = b.save(BuildPart::Tune);
    CHECK(tune.find("\"ecu.spark\"") != std::string::npos);
    CHECK(tune.find("\"engine.idle\"") == std::string::npos);

    // another build's tune over this one: its ecu entries replace these, the engine's and the sound's stay
    Build other(sim->fields());
    REQUIRE(other.setSource("ecu.spark", src("the tuner's map", "fitted")));
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(other.save(BuildPart::Tune), BuildPart::Tune, warnings, error));
    Build::FieldSource s;
    REQUIRE(b.source("ecu.spark", s));
    CHECK(s.confidence == "fitted");
    CHECK(b.source("engine.idle", s));
    CHECK(b.source("sound.harmonics", s));
    // a tune without sources takes the ecu's away and only those
    REQUIRE(b.load(Build(sim->fields()).save(BuildPart::Tune), BuildPart::Tune, warnings, error));
    CHECK_FALSE(b.source("ecu.spark", s));
    CHECK(b.source("engine.idle", s));
    REQUIRE(b.undo());   // the load is one step, its sources with it
    CHECK(b.source("ecu.spark", s));
}

TEST_CASE("a source for no field, or of a confidence outside the list, is kept as written, said once by sourceNotes and "
          "not by the load's warnings",
          "[build][sources]")
{
    const auto sim = standinSim();
    const std::string file = R"({"format": "tee-build", "version": 1, "name": "x", "notes": "",
        "sources": {"engine.noSuchField": {"source": "a later program's", "confidence": "published"},
                    "engine.idle": {"source": "a friend", "confidence": "hearsay"},
                    "engine.redline": "just text"},
        "spec": {}})";
    Build b(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(b.load(file, BuildPart::Whole, warnings, error));
    CHECK(warnings.empty());   // a note, not a value: no warning on any load
    const std::string notes = b.sourceNotes();
    INFO(notes);
    CHECK(notes.find("2 sources") == 0);
    CHECK(notes.find("engine.idle \"hearsay\"") != std::string::npos);
    CHECK(notes.find("engine.redline (not an object)") != std::string::npos);
    CHECK(notes.find("noSuchField") == std::string::npos);   // a path no field has is no fault
    CHECK(b.get("engine.idle") == 80);   // never applied
    const std::string saved = b.save();
    CHECK(saved.find("\"engine.noSuchField\"") != std::string::npos);
    CHECK(saved.find("\"hearsay\"") != std::string::npos);
    CHECK(saved.find("\"just text\"") != std::string::npos);

    // "sources" not an object: a damaged file, said once on its load, none read
    Build c(sim->fields());
    REQUIRE(c.load(R"({"format": "tee-build", "version": 1, "sources": [1, 2], "spec": {}})", BuildPart::Whole,
                   warnings, error));
    REQUIRE(warnings.size() == 1);
    CHECK(warnings[0].find("\"sources\" is not an object") != std::string::npos);
    CHECK(c.sources().empty());
}

TEST_CASE("sources move no hash: two builds that differ only in their sources hash alike", "[build][sources]")
{
    const auto sim = standinSim();
    Build a(sim->fields()), b(sim->fields());
    a.set("engine.redline", 700);
    b.set("engine.redline", 700);
    REQUIRE(b.setSources({{"engine.redline", src("sheet", "published")}, {"ecu.spark", src("class", "class")}}));
    CHECK(a.hash() == b.hash());
    CHECK(Build::diff(a, b).empty());
    CHECK_FALSE(b.sourcesText().empty());
    // and read back from its file, the same
    Build c(sim->fields());
    std::vector<std::string> warnings;
    std::string error;
    REQUIRE(c.load(b.save(), BuildPart::Whole, warnings, error));
    CHECK(c.hash() == a.hash());
}

// ---- what a load found (docs/handoffs/fp-load-warnings.md) ----------------------------------------------------------
namespace
{
    std::vector<LoadNote> live(const Build& b)
    {
        std::vector<LoadNote> out;
        for (const LoadNote& n : b.loadNotes())
            if (!n.spent)
                out.push_back(n);
        return out;
    }

    void put(Build& b, const std::string& spec, BuildPart part = BuildPart::Whole, const std::string& head = {})
    {
        std::vector<std::string> warnings;
        std::string error;
        const bool ok = b.load(R"({"format": "tee-build", "version": 1, )" + head + R"("spec": )" + spec + "}", part, warnings, error);
        INFO(error);
        REQUIRE(ok);
    }
}

TEST_CASE("a load's notes: the field, what the file had and what the build has, of each kind", "[build][notes]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    CHECK(b.loads() == 0);
    put(b, R"({"engine": {"idle": 5, "layout": 1.5, "starter": "maybe", "new": 3},
               "sound": {"harmonics": [0.1, 0.2, 7.0, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
                                       1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0]}})");
    CHECK(b.loads() == 1);
    using K = LoadNote::Kind;
    const auto of = [&](const std::string& path, K kind) {
        for (const LoadNote& n : live(b))
            if (n.path == path && n.kind == kind)
                return n;
        FAIL("no note of " << path);
        return LoadNote{};
    };
    const LoadNote idle = of("spec.engine.idle", K::cut);
    CHECK(idle.had == 5.0);
    CHECK(idle.has == 40.0);
    CHECK(idle.file);
    CHECK(idle.changed());
    CHECK(of("spec.engine.layout", K::whole).had == 1.5);
    CHECK(of("spec.engine.layout", K::whole).has == 1.0);
    CHECK(of("spec.engine.starter", K::kind).has == 1.0);
    CHECK_FALSE(of("spec.engine.new", K::kept).changed());
    const std::size_t room = b.values(b.fieldOf("sound.harmonics")).size();
    CHECK(of("spec.sound.harmonics", K::shortened).had == 34.0);
    CHECK(of("spec.sound.harmonics", K::shortened).has == static_cast<double>(room));
    CHECK(of("spec.sound.harmonics", K::cut).index == 2);
    CHECK(of("spec.sound.harmonics", K::cut).had == 7.0);
    // a file with nothing to say of it: the list is empty again
    put(b, R"({"engine": {"idle": 90}})");
    CHECK(b.loadNotes().empty());
    CHECK(b.loads() == 2);
}

TEST_CASE("a load's notes go with the document: undo and redo of the load, and a new build", "[build][notes][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    put(b, R"({"engine": {"idle": 5}})");
    put(b, R"({"engine": {"idle": 7000}})");
    REQUIRE(live(b).size() == 1);
    CHECK(live(b)[0].had == 7000.0);
    REQUIRE(b.undo());
    REQUIRE(live(b).size() == 1);
    CHECK(live(b)[0].had == 5.0);
    REQUIRE(b.redo());
    CHECK(live(b)[0].had == 7000.0);
    b.reset(BuildPart::Whole);
    CHECK(b.loadNotes().empty());
    REQUIRE(b.undo());
    CHECK(live(b)[0].had == 7000.0);
}

TEST_CASE("an edit of the field spends its note, and its undo gives it back; another's edit and the bake's do not",
          "[build][notes][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    put(b, R"({"engine": {"idle": 5}, "sound": {"harmonics": [9.0, 8.0]}})");
    REQUIRE(live(b).size() == 3);
    REQUIRE(b.set("engine.redline", 700));
    CHECK(live(b).size() == 3);
    REQUIRE(b.set("engine.idle", 60));
    CHECK(live(b).size() == 2);
    // set by hand to what the load had made of it: still the person's own
    REQUIRE(b.set("engine.idle", 40));
    CHECK(live(b).size() == 2);
    REQUIRE(b.undo());
    REQUIRE(b.undo());
    CHECK(live(b).size() == 3);
    REQUIRE(b.redo());
    CHECK(live(b).size() == 2);
    REQUIRE(b.undo());
    // one element of a list: its own line alone
    REQUIRE(b.set("sound.harmonics", 0.25, 1));
    REQUIRE(live(b).size() == 2);
    CHECK(live(b)[1].index == 0);
    REQUIRE(b.undo());
    // dragged out and back in one gesture: nothing was edited; and one taken back whole
    b.beginGesture();
    REQUIRE(b.set("engine.idle", 60));
    CHECK(live(b).size() == 2);
    REQUIRE(b.set("engine.idle", 40));
    b.endGesture();
    CHECK(live(b).size() == 3);
    b.beginGesture();
    REQUIRE(b.set("engine.idle", 60));
    REQUIRE(b.set("engine.idle", 61));
    b.abandonGesture();
    b.endGesture();
    CHECK(live(b).size() == 3);
    // the bake's own write is nobody's edit
    REQUIRE(b.setValuesOutside(b.fieldOf("engine.idle"), {55.0}));
    CHECK(live(b).size() == 3);
}

TEST_CASE("a part's load: its sections' notes in place of theirs, the rest kept, and undo brings the list back",
          "[build][notes][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    put(b, R"({"engine": {"idle": 5}, "ecu": {"mystery": 1}})");
    REQUIRE(live(b).size() == 2);
    put(b, R"({"engine": {"idle": 7000}})", BuildPart::Engine);
    REQUIRE(live(b).size() == 2);
    CHECK(live(b)[0].path == "spec.ecu.mystery");
    CHECK(live(b)[1].had == 7000.0);
    CHECK_FALSE(live(b)[1].file);
    REQUIRE(b.undo());
    REQUIRE(live(b).size() == 2);
    CHECK(live(b)[0].had == 5.0);
    CHECK(live(b)[0].file);
    REQUIRE(b.redo());
    CHECK(live(b)[1].had == 7000.0);
    REQUIRE(b.undo());

    // the fields alone, by a caller's own reading of the file (files::applyFields)
    Build other(sim->fields());
    put(other, R"({"engine": {"idle": 9000, "redline": 1}, "boost": {"mystery": 2}})");
    const int idle = b.fieldOf("engine.idle");
    b.beginGesture();
    REQUIRE(b.setValues(idle, other.values(idle)));
    b.noteLoaded({idle}, other.loadNotes());
    b.endGesture();
    REQUIRE(live(b).size() == 2);
    CHECK(live(b)[1].had == 9000.0);
    CHECK_FALSE(live(b)[1].file);
    REQUIRE(b.undo());
    CHECK(live(b)[0].had == 5.0);
}

// C, 24 Dec: the list was empty before, so nothing was journaled, and the undo left the load's lines standing
TEST_CASE("a part's load into a build with nothing said, undone, says nothing", "[build][notes][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    const double was = b.get("engine.idle");
    put(b, R"({"engine": {"idle": 7000}})", BuildPart::Engine);
    REQUIRE(live(b).size() == 1);
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == was);
    CHECK(b.loadNotes().empty());
    REQUIRE(b.redo());
    CHECK(live(b).size() == 1);
    REQUIRE(b.undo());

    // by a caller's own reading of the file
    Build other(sim->fields());
    put(other, R"({"engine": {"idle": 9000}})");
    const int idle = b.fieldOf("engine.idle");
    b.beginGesture();
    REQUIRE(b.setValues(idle, other.values(idle)));
    b.noteLoaded({idle}, other.loadNotes());
    b.endGesture();
    REQUIRE(live(b).size() == 1);
    REQUIRE(b.undo());
    CHECK(b.get("engine.idle") == was);
    CHECK(b.loadNotes().empty());

    // one that changes nothing is still no step
    const std::uint64_t step = b.undoStep();
    put(b, b.save().substr(b.save().find("\"spec\":") + 7, b.save().rfind('}') - b.save().find("\"spec\":") - 7), BuildPart::Engine);
    CHECK(b.undoStep() == step);
}

TEST_CASE("one element back where it was in a gesture: its note is not spent by the redo", "[build][notes][undo]")
{
    const auto sim = standinSim();
    Build b(sim->fields());
    put(b, R"({"sound": {"harmonics": [9.0, 8.0]}})");
    REQUIRE(live(b).size() == 2);
    const double made = b.get("sound.harmonics", 0);
    b.beginGesture();
    REQUIRE(b.set("sound.harmonics", 0.25, 0));
    REQUIRE(b.set("sound.harmonics", 0.25, 1));
    REQUIRE(b.set("sound.harmonics", made, 0));
    b.endGesture();
    CHECK(live(b).size() == 1);
    REQUIRE(b.undo());
    CHECK(live(b).size() == 2);
    REQUIRE(b.redo());
    REQUIRE(live(b).size() == 1);
    CHECK(live(b)[0].index == 0);
}

// VER-S, 24 Dec: a point that was not a number was left out without a word, and every later one stood one row off its cells
TEST_CASE("a table with a point or a cell that is not a number, or is missing, is not read in part: said, and its default",
          "[build][json][notes]")
{
    const auto sim = standinSim();
    using K = LoadNote::Kind;
    const auto spark = [&](const std::string& table, const std::string& path = "ecu.spark") {
        Build b(sim->fields());
        const std::size_t dot = path.find('.');
        put(b, "{\"" + path.substr(0, dot) + "\": {\"" + path.substr(dot + 1) + "\": " + table + "}}");
        return b;
    };
    const Build plain(sim->fields());
    for (const char* odd : {R"({"x": [100, null, 300], "y": [0, 1], "z": [[1, 2], [3, 4], [5, 6]]})",
                            R"({"x": [100, 200], "y": [0, true], "z": [[1, 2], [3, 4]]})",
                            R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2], 3]})",
                            R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2], [3, "4"]]})",
                            R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2]]})",
                            R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2], [3]]})",
                            R"({"x": [100, 200], "y": [0, 1]})"})
    {
        INFO(odd);
        const Build b = spark(odd);
        REQUIRE(b.loadNotes().size() == 1);
        CHECK(b.loadNotes()[0].kind == K::kind);
        CHECK(b.loadNotes()[0].path == "spec.ecu.spark");
        CHECK(b.hash() == plain.hash());
    }
    for (const char* odd : {R"({"x": [0, "300", 600], "y": [1, 2, 3]})", R"({"x": [0, 300, 600], "y": [1, 2]})"})
    {
        INFO(odd);
        const Build b = spark(odd, "engine.torqueShape");
        REQUIRE(b.loadNotes().size() == 1);
        CHECK(b.loadNotes()[0].kind == K::kind);
        CHECK(b.hash() == plain.hash());
    }
    // rows, or cells, that no point stands for: the table is read, and what was left out is said
    for (const char* more : {R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2], [3, 4], [5, 6]]})",
                             R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2], [3, 4, 5]]})"})
    {
        INFO(more);
        const Build b = spark(more);
        REQUIRE(b.loadNotes().size() == 1);
        CHECK(b.loadNotes()[0].kind == K::shortened);
        CHECK(b.loadNotes()[0].had == 3.0);
        CHECK(b.loadNotes()[0].has == 2.0);
        CHECK(b.get("ecu.spark", 32 + 17) == 4.0);
    }
    const Build whole = spark(R"({"x": [100, 200], "y": [0, 1], "z": [[1, 2], [3, 4]]})");
    CHECK(whole.loadNotes().empty());
    CHECK(whole.get("ecu.spark", 32 + 17) == 4.0);
}

// VER-S, 24 Dec: the edit's change ended where it began and went, and the first list, put aside by the load, stayed spent
TEST_CASE("a cut field edited, then a build loaded in the same gesture, undone: the first list's line stands", "[build][notes][undo]")
{
    const auto sim = standinSim();
    for (const BuildPart part : {BuildPart::Whole, BuildPart::Engine})
    {
        Build b(sim->fields());
        put(b, R"({"engine": {"idle": 5}})");
        b.beginGesture();
        REQUIRE(b.set("engine.idle", 60));
        put(b, R"({"engine": {"idle": 6, "redline": 700}})", part);
        b.endGesture();
        REQUIRE(live(b).size() == 1);
        CHECK(live(b)[0].had == 6.0);
        REQUIRE(b.undo());
        CHECK(b.get("engine.idle") == 40.0);
        REQUIRE(live(b).size() == 1);
        CHECK(live(b)[0].had == 5.0);
    }
}

// VER-S, 24 Dec: the same file loaded again makes no step, and the redo's edit was of the list before it
TEST_CASE("an edit redone, or undone to, past a load that made no step: the line does not stand for another value",
          "[build][notes][undo]")
{
    const auto sim = standinSim();
    const char* file = R"({"engine": {"idle": 5, "torqueShape": 3}})";
    Build b(sim->fields());
    const auto standing = [&] {
        int n = 0;
        for (const LoadNote& note : b.loadNotes())
            n += b.stands(note) ? 1 : 0;
        return n;
    };
    put(b, file);
    REQUIRE(standing() == 2);
    REQUIRE(b.set("engine.idle", 60));
    REQUIRE(b.setCurve("engine.torqueShape", {0, 300}, {1, 1}));
    CHECK(standing() == 0);
    REQUIRE(b.undo());
    REQUIRE(b.undo());
    put(b, file);
    CHECK(standing() == 2);
    REQUIRE(b.redo());
    CHECK(b.get("engine.idle") == 60.0);
    CHECK(standing() == 1);
    REQUIRE(b.redo());
    CHECK(standing() == 0);

    // edited, and by hand back to what the load had made; loaded again; undone to the edit
    Build c(sim->fields());
    put(c, R"({"engine": {"idle": 5}})");
    REQUIRE(c.set("engine.idle", 60));
    REQUIRE(c.set("engine.idle", 40));
    put(c, R"({"engine": {"idle": 5}})");
    REQUIRE(c.loadNotes().size() == 1);
    CHECK(c.stands(c.loadNotes()[0]));
    REQUIRE(c.undo());
    CHECK(c.get("engine.idle") == 60.0);
    CHECK_FALSE(c.stands(c.loadNotes()[0]));
}
