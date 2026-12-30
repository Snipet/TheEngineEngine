// tests/shell/frame/LoadWordsTest.cpp: what a load found, in a person's words and units (ui/kit/bind/host/LoadWords.h),
// over the simulator's own document (docs/handoffs/fp-load-warnings.md).
#include "kit/bind/host/BuildDoc.h"
#include "kit/bind/host/LoadWords.h"

#include "player/SimAdapter.h"
#include "support/SharedSim.h"
#include "tee/Build.h"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <memory>
#include <string>
#include <vector>

using namespace tee;

namespace
{
    struct Rig
    {
        std::unique_ptr<player::SimAdapter> sim;
        std::unique_ptr<ui::BuildDoc> doc;
        ui::Units units;

        Rig()
        {
            player::SimAdapter::Options o;
            o.directory = std::filesystem::path(TEE_SOURCE_SIM_DIR);
            std::string errors;
            sim = test::sharedAdapter(errors, o);
            INFO(errors);
            REQUIRE(sim != nullptr);
            doc = std::make_unique<ui::BuildDoc>(sim->build());
        }

        void load(const std::string& spec)
        {
            std::vector<std::string> warnings;
            std::string error;
            REQUIRE(sim->build().load(R"({"format": "tee-build", "version": 1, "spec": )" + spec + "}", BuildPart::Whole, warnings,
                                      error));
        }
        std::string sentence() const { return ui::loadSentence(sim->build(), *doc, units); }
        std::vector<std::string> lines() const { return ui::loadNoteLines(sim->build(), *doc, units); }
        std::string asks() const { return ui::cutWords(sim->build().loadNotes(), *doc, units); }
    };
}

TEST_CASE("load words: one value cut, several, and none", "[shell][load-words][sharedsim]")
{
    Rig rig;
    rig.load(R"({"engine": {"idleTrim": 100}})");
    CHECK(rig.sentence().empty());
    CHECK(rig.lines().empty());
    CHECK(rig.asks().empty());

    rig.load(R"({"engine": {"idleTrim": 1500}})");
    CHECK(rig.sentence() == "1 value was out of its range and was cut: Idle trim 1500 to 800 rpm");
    REQUIRE(rig.lines().size() == 1);
    CHECK(rig.lines()[0] == "Idle trim: 1500 in the file, out of its range; cut to 800 rpm");
    CHECK(rig.asks() == "The file has Idle trim 1500; this build has 800.");

    // a part loaded into that build: the sentence is of that load alone, the list of both
    {
        std::vector<std::string> warnings;
        std::string error;
        REQUIRE(rig.sim->build().load(R"({"format": "tee-build", "version": 1, "part": "car", "spec": {"car": {"mass": 1}}})",
                                      BuildPart::Car, warnings, error));
        CHECK(rig.sentence().rfind("1 value was out of its range and was cut: Mass ", 0) == 0);
        CHECK(rig.lines().size() == 2);
    }

    rig.load(R"({"engine": {"idleTrim": 1500, "compression": 40}, "car": {"mass": 1}})");
    const std::string s = rig.sentence();
    INFO(s);
    CHECK(s.rfind("3 values were cut: ", 0) == 0);
    CHECK(s.ends_with(", and 2 more: see GARAGE"));
    CHECK(ui::loadSentences(rig.sim->build(), *rig.doc, rig.units).back() == "3 values were cut: see GARAGE");
    CHECK(rig.asks().find(", and 2 more values differ.") != std::string::npos);
    CHECK(rig.lines().size() == 3);
}

TEST_CASE("load words: every kind, the person's units, an array's element, and a value a hair out", "[shell][load-words][sharedsim]")
{
    Rig rig;
    // a pipe's bore of 2 mm is refused (under the least stated), and what is not known is in the list alone
    rig.load(R"({"exhaust": {"crossD": 0.002}, "nosuch": {"thing": 3}})");
    INFO(rig.sentence());
    CHECK(rig.sentence().rfind("1 value is not as the file has it: ", 0) == 0);
    CHECK(rig.sentence().find("2.0 mm to derived") != std::string::npos);
    REQUIRE(rig.lines().size() == 2);
    CHECK(rig.lines()[0].find("2.0 mm in the file, under the least it can be; derived instead") != std::string::npos);
    CHECK(rig.lines()[1] == "nosuch.thing: this version does not know it; kept, and written back when you save");
    CHECK(rig.asks().find("2.0; this build has it derived") != std::string::npos);
    REQUIRE(rig.units.choose(ui::Quantity::length, "in"));
    INFO(rig.sentence());
    CHECK(rig.sentence().find(" in to derived") != std::string::npos);

    REQUIRE(rig.units.choose(ui::Quantity::length, "mm"));
    // one of a list refused: the loader derives them all, and that is said
    rig.load(R"({"exhaust": {"primD": [0.04, 0.002, 0.05]}})");
    REQUIRE(rig.lines().size() == 1);
    INFO(rig.lines()[0]);
    CHECK(rig.lines()[0].rfind("Primary bore 2: 2.0 mm in the file, under the least it can be; the whole list derived instead", 0)
          == 0);
    CHECK(rig.sim->build().get("exhaust.primD", 0) == 0.0);

    rig.load(R"({"engine": {"layout": "Sideways", "idleTrim": 800.0000001}, "car": {"gears": 5.5}})");
    const std::vector<std::string> lines = rig.lines();
    REQUIRE(lines.size() == 3);
    CHECK(lines[0].find("Layout: not a value it can take in the file; its default, ") == 0);
    CHECK(lines[1] == "Idle trim: 800.0000001 in the file, out of its range; cut to 800 rpm");
    CHECK(lines[2].find("5.5 in the file, not a whole number; read as 5") != std::string::npos);

    // an element of a list is named by its place
    const Fields& fields = rig.sim->build().fields();
    for (const FieldInfo& f : fields.all())
        if (f.block == "spec" && f.kind == FieldKind::Array && f.scalar == Scalar::Float && f.hasRange() && !f.hidden
            && f.extents.size() == 1 && f.count > 2 && f.path.rfind("spec.car.", 0) == 0)
        {
            const std::string name = f.path.substr(9);
            rig.load(R"({"car": {")" + name + R"(": [)" + std::to_string(*f.minimum) + ", " + std::to_string(*f.maximum * 2 + 1)
                     + "]}}");
            INFO(name << ": " << rig.sentence());
            REQUIRE(rig.lines().size() == 1);
            CHECK(rig.lines()[0].rfind(f.label + " 2: ", 0) == 0);
            return;
        }
    FAIL("no list of the car's to try");
}
