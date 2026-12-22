// tests/host/ValidationTest.cpp: the validation machine (card C, section 8) and ctest's fast subset of
// content/validation/, and content/scenarios/' own assertions, on the simulator once it is there.
#include "Support.h"

#include <algorithm>

#include "tee/Validation.h"

#include <catch2/catch_test_macros.hpp>

using namespace tee;
using namespace tee::test;

namespace
{
    const std::filesystem::path kRoot = TEE_SOURCE_DIR;

    bool haveSim()
    {
        return std::filesystem::exists(kRoot / "sim" / "engine.fm");
    }
} // namespace

TEST_CASE("a validation file is read, refused without its sources, and run on the stand-in", "[validation]")
{
    Validation v;
    std::string error;
    CHECK_FALSE(Validation::parse(R"({"format": "tee-validation", "targets": [{"scenario": "x", "range": [0, 1]}]})", "v",
                                  v, error));
    CHECK(error.find("source") != std::string::npos);

    const std::filesystem::path dir = kRoot / "out" / "tests" / "validation";
    std::filesystem::create_directories(dir / "scenarios");
    std::ofstream(dir / "scenarios" / "run.json") << R"({"format": "tee-scenario", "seconds": 4, "events": [
        {"t": 0, "ctl": {"ignition": 2}}, {"t": 1, "ctl": {"ignition": 1, "throttle": 1}}]})";
    REQUIRE(Validation::parse(R"({"format": "tee-validation", "version": 1, "targets": [
        {"name": "limiter", "scenario": "run", "tel": "engine.speed", "measure": "max", "during": [3, 4],
         "relativeTo": "engine.redline", "range": [0.97, 1.03], "source": "the stand-in cuts at its redline"},
        {"name": "a level", "scenario": "run", "audio": "peak", "range": [0.5, 1], "source": "too loud for the stand-in"},
        {"name": "torque", "dyno": {"steps": [300]}, "measure": "maxTorque", "range": [450, 480],
         "source": "500 - 0.08 * 300 - 5"},
        {"name": "absent", "scenario": "run", "tel": "boost.nothing", "measure": "max", "range": [0, 1], "source": "-"},
        {"name": "place", "dyno": {"steps": [300, 400]}, "measure": "speedAtMaxTorque", "range": [340, 360],
         "source": "471 and 463 N m: both within 2 %, one span 300 to 400, centre 350"}]})",
                              "v", v, error));
    std::vector<ValidationRow> rows;
    REQUIRE(runValidation(standinSim(), v, dir, false, rows, error));
    REQUIRE(rows.size() == 5);
    // the speed at peak torque read as its place through the run: the highest point (300) is outside the band, the
    // span's centre is in it
    CHECK(rows[4].pass);
    CHECK(std::fabs(*rows[4].measured - 350.0) < 0.5);
    CHECK(rows[4].how.find("place:") != std::string::npos);
    CHECK(rows[0].pass);
    CHECK_FALSE(rows[1].pass);
    CHECK(rows[2].pass);
    CHECK(std::fabs(*rows[2].measured - 471.0) < 0.5);
    CHECK_FALSE(rows[3].measured.has_value());
    CHECK(validationTable(rows).find("FAIL") != std::string::npos);
}

namespace
{
    // A curve every 10 rad/s from 300 to 700 at `low`, with `level` from `from` to `to`, and the highest point (`level`
    // + 1) at `top`.
    void flat(double from, double to, double top, std::vector<double>& speeds, std::vector<double>& values,
              double level = 100.0, double low = 80.0)
    {
        for (double s = 300.0; s <= 700.0; s += 10.0)
        {
            speeds.push_back(s);
            values.push_back(s == top ? level + 1.0 : s >= from && s <= to ? level : low);
        }
    }

    ValidationTarget speedTarget(double low, double high, bool point = false)
    {
        ValidationTarget t;
        t.name = "Speed at peak torque";
        t.measure = "speedAtMaxTorque";
        t.low = low;
        t.high = high;
        t.placePoint = point;
        return t;
    }
} // namespace

TEST_CASE("a speed at peak is read as its place: its first span reaches the band, its centre near it", "[validation]")
{
    // the band 500 to 540 rad/s: widened by half its width, 480 to 560
    SECTION("a plateau wider than its band fails by its centre, though its highest point is in the band")
    {
        std::vector<double> speeds, values;
        flat(300.0, 520.0, 510.0, speeds, values);   // the span 300 to 520 reaches the band; its centre 410 is far under
        ValidationRow row;
        const ValidationTarget t = speedTarget(500.0, 540.0);
        row.target = &t;
        readPlace(t, speeds, values, row);
        REQUIRE(row.measured);
        CHECK(*row.measured == 410.0);
        CHECK_FALSE(row.pass);
        CHECK(row.how == "place: 2865 to 4966 rpm, centre 3915 (highest point 4870)");
        // read at the point (as before), the same curve passes: the width the rule does not let pass
        const ValidationTarget p = speedTarget(500.0, 540.0, true);
        ValidationRow at;
        readPlace(p, speeds, values, at);
        CHECK(*at.measured == 510.0);
        CHECK(at.pass);
    }
    SECTION("a narrow plateau passes by its centre, though its highest point is outside the band")
    {
        std::vector<double> speeds, values;
        flat(470.0, 510.0, 470.0, speeds, values);   // the span 470 to 510 reaches the band; its centre 490 within 480
        ValidationRow row;
        const ValidationTarget t = speedTarget(500.0, 540.0);
        readPlace(t, speeds, values, row);
        CHECK(*row.measured == 490.0);
        CHECK(row.pass);
        // "place": "point": the highest point's speed, 470, a miss
        const ValidationTarget p = speedTarget(500.0, 540.0, true);
        ValidationRow at;
        readPlace(p, speeds, values, at);
        CHECK(*at.measured == 470.0);
        CHECK_FALSE(at.pass);
        CHECK(at.how.find("place: point") != std::string::npos);
    }
    SECTION("a span that does not reach the band fails, though its centre is within the widened band")
    {
        std::vector<double> speeds, values;
        flat(480.0, 490.0, 480.0, speeds, values);   // centre 485, within 480 to 560; the span stops at 490
        ValidationRow row;
        readPlace(speedTarget(500.0, 540.0), speeds, values, row);
        CHECK(*row.measured == 485.0);
        CHECK_FALSE(row.pass);
    }
    SECTION("the slack is half the band's width on each side: a centre past it fails though its span reaches the band")
    {
        // the band 500 to 540 (width 40): a centre within 480 to 560 passes; one past it, by a little or by up to a whole
        // band (a wider slack), fails, though the span reaches into the band; one on its edge passes (a narrower slack)
        const auto span = [](double from, double to) {
            PeakSpan s;
            s.from = from;
            s.to = to;
            s.centre = 0.5 * (from + to);
            return s;
        };
        CHECK(placePasses(span(460.0, 500.0), 500.0, 540.0));         // below: centre 480, on the slack's edge
        CHECK_FALSE(placePasses(span(458.0, 500.0), 500.0, 540.0));   // below: centre 479, just past it
        CHECK(placePasses(span(540.0, 580.0), 500.0, 540.0));         // above: centre 560, on the edge
        CHECK_FALSE(placePasses(span(540.0, 582.0), 500.0, 540.0));   // above: centre 561, just past it
    }
    SECTION("two tops within the share: the highest point's judged, the other printed")
    {
        std::vector<double> speeds, values;
        flat(300.0, 320.0, 610.0, speeds, values);   // the lower hump 300 to 320 at 100 ...
        for (std::size_t i = 0; i < speeds.size(); ++i)   // ... the upper 600 to 620, its highest at 610
            if (speeds[i] >= 600.0 && speeds[i] <= 620.0 && values[i] < 100.0)
                values[i] = 100.0;
        ValidationRow row;
        readPlace(speedTarget(590.0, 630.0), speeds, values, row);
        CHECK(*row.measured == 610.0);
        CHECK(row.pass);
        CHECK(row.how.find("two tops: 2865 to 3056") != std::string::npos);
    }
    SECTION("no point: not measurable")
    {
        ValidationRow row;
        readPlace(speedTarget(500.0, 540.0), {}, {}, row);
        CHECK_FALSE(row.measured);
        CHECK(row.why.find("not measurable") != std::string::npos);
    }
    SECTION("the file's \"place\": \"point\" is read; any other place is refused")
    {
        Validation v;
        std::string error;
        REQUIRE(Validation::parse(R"({"format": "tee-validation", "targets": [{"name": "s", "dyno": {"steps": [300]},
            "measure": "speedAtMaxTorque", "place": "point", "range": [0, 1], "source": "-"}]})", "v", v, error));
        CHECK(v.targets[0].placePoint);
        CHECK_FALSE(Validation::parse(R"({"format": "tee-validation", "targets": [{"name": "s", "dyno": {"steps": [300]},
            "measure": "speedAtMaxTorque", "place": "span", "range": [0, 1], "source": "-"}]})", "v", v, error));
        CHECK(error.find("place") != std::string::npos);
    }
}

namespace
{
    // The fast targets of the files named (empty: every file of content/validation/)
    void fastTargetsPass(const std::vector<std::string>& names)
    {
        std::string error;
        auto sim = compiled(kRoot / "sim", {}, error);
        REQUIRE(sim != nullptr);
        for (const auto& entry : std::filesystem::directory_iterator(kRoot / "content" / "validation"))
        {
            if (!entry.is_regular_file() || entry.path().extension() != ".json")
                continue;   // another package's subdirectory, a note: only the files here are this test's
            if (!names.empty()
                && std::find(names.begin(), names.end(), entry.path().stem().string()) == names.end())
                continue;
            CAPTURE(entry.path().filename().string());
            Validation v;
            REQUIRE(Validation::loadFile(entry.path(), v, error));
            std::vector<ValidationRow> rows;
            REQUIRE(runValidation(sim, v, kRoot / "content", true, rows, error));
            UNSCOPED_INFO(validationTable(rows));
            for (const ValidationRow& r : rows)
                CHECK((!r.measured || r.pass));
        }
    }
} // namespace

TEST_CASE("the fast targets of content/validation pass on the simulator", "[validation][sim]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    fastTargetsPass({"default"});   // the quick form; every file: [nightly] below
}

TEST_CASE("the fast targets of every file of content/validation pass on the simulator", "[validation][sim][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    fastTargetsPass({});
}

TEST_CASE("content/scenarios' assertions hold on the default build", "[scenario][sim][nightly]")
{
    if (!haveSim())
        SKIP("sim/engine.fm is not there yet");
    std::string error;
    auto sim = compiled(kRoot / "sim", {}, error);
    REQUIRE(sim != nullptr);
    for (const auto& entry : std::filesystem::directory_iterator(kRoot / "content" / "scenarios"))
    {
        if (!entry.is_regular_file() || entry.path().extension() != ".json")
            continue;   // another package's subdirectory, a note: only the files here are this test's
        CAPTURE(entry.path().filename().string());
        Timeline t;
        REQUIRE(loadTimeline(entry.path(), t, error));
        SimHost host;
        REQUIRE(host.attach(sim, offline(t.rate, t.block), error));
        Build build(host.fields());
        build.attach(&host);
        RunResult run;
        REQUIRE(runTimeline(host, build, t, {}, run, error));
        std::vector<std::string> lines;
        const bool pass = checkAssertions(t, run, lines);
        for (const std::string& line : lines)
            UNSCOPED_INFO(line);
        CHECK(pass);
    }
}
