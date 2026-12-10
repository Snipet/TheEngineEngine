// tests/host/ValidateToolTest.cpp: tee-validate --sources, the content gate on each field's source (docs/formats.md,
// "sources"): every shipped build's entries of the list (none carries the object yet), and a planted entry outside
// it failing the run. On the stand-in program (the gate reads the sources, not the values): no simulation.
#include "Support.h"

#include <catch2/catch_test_macros.hpp>

#include <cstdlib>
#include <fstream>
#if !defined(_WIN32)
#include <sys/wait.h>
#endif

using namespace tee;
using namespace tee::test;

namespace
{
    int runValidate(const std::string& arguments)
    {
        const std::string command = std::string("\"") + TEE_BIN_DIR + "/tee-validate\" " + arguments;
#if defined(_WIN32)
        const std::string line = "\"" + command + "\"";   // cmd /c strips the outer pair of quotes
#else
        const std::string& line = command;
#endif
        const int status = std::system(line.c_str());
#if defined(_WIN32)
        return status;
#else
        return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
#endif
    }

    void write(const std::filesystem::path& file, const char* text)
    {
        std::filesystem::create_directories(file.parent_path());
        std::ofstream(file, std::ios::binary) << text;
    }
} // namespace

TEST_CASE("tee-validate --sources passes the shipped builds and fails a source outside the list", "[tools][sources]")
{
    const std::string standin = std::string("--sim \"") + TEE_STANDIN_DIR + "\"";
    // the shipped content as it is
    CHECK(runValidate("--sources " + standin + " --content \"" + std::string(TEE_SOURCE_DIR) + "/content\"") == 0);

    // a planted content: one build whose sources are of the list, one with an entry outside it, one .json no build
    const std::filesystem::path dir = std::filesystem::path(TEE_SOURCE_DIR) / "out" / "tests" / "validate-sources";
    std::filesystem::remove_all(dir);
    write(dir / "builds" / "cited.json", R"({"format": "tee-build", "version": 1,
        "sources": {"engine.idle": {"source": "the sheet", "confidence": "published"}}, "spec": {}})");
    write(dir / "builds" / "data" / "table.json", R"({"rows": [1, 2]})");
    CHECK(runValidate("--sources " + standin + " --content \"" + dir.string() + "\"") == 0);
    write(dir / "builds" / "uncited.json", R"({"format": "tee-build", "version": 1,
        "sources": {"engine.idle": {"source": "a friend", "confidence": "hearsay"}}, "spec": {}})");
    CHECK(runValidate("--sources " + standin + " --content \"" + dir.string() + "\"") == 1);
    std::filesystem::remove(dir / "builds" / "uncited.json");
    CHECK(runValidate("--sources " + standin + " --content \"" + dir.string() + "\"") == 0);

    // X's three (10 Dec), each alone beside the cited build: each fails the run
    const auto failsAlone = [&](const char* file, const char* text) {
        write(dir / "builds" / file, text);
        const int rc = runValidate("--sources " + standin + " --content \"" + dir.string() + "\"");
        std::filesystem::remove(dir / "builds" / file);
        return rc;
    };
    // G1: "sources" not an object (a load warning, which the gate reads)
    CHECK(failsAlone("g1.json", R"({"format": "tee-build", "version": 1, "sources": "published, all of it", "spec": {}})")
          == 1);
    // G2: a source for no field of this program (a typo is no citation)
    CHECK(failsAlone("g2.json", R"({"format": "tee-build", "version": 1,
        "sources": {"engine.boer": {"source": "the sheet", "confidence": "published"}}, "spec": {}})") == 1);
    // G3: a build file cut short (no JSON): a broken file, not a table's data
    CHECK(failsAlone("g3.json", R"({"format": "tee-build", "version": 1, "sources": {"engine.idle": {"sou)") == 1);
    // and a source written under the Spec's own path (the one spelling is set_fields')
    CHECK(failsAlone("spec.json", R"({"format": "tee-build", "version": 1,
        "sources": {"spec.engine.idle": {"source": "the sheet", "confidence": "published"}}, "spec": {}})") == 1);
    std::filesystem::remove_all(dir);
}
