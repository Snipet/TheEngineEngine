// tools/tee-validate: builds held to what they should measure as (content/validation/; docs/formats.md, "A
// validation"): runs the dyno and the scenarios each file needs, and prints a table: target, range, measured, pass.
//
//   tee-validate                       every file of content/validation/
//   tee-validate v8 large-diesel       those files (a name, or a path)
//   tee-validate --fast                only the targets marked "fast" (what ctest runs)
//   --sim DIR (sim/ by default), --content DIR (content/ by default)
// Each file is run twice: on the build with every model switch at the reference's setting (tee::referenceSettings), and
// on the build as it is (the simulator at its defaults); the table shows both, then which targets each misses. A
// target the reference misses is reported, not failed: the reference is the baseline, and the packages bring the
// simulator inside. Exit 0 unless the simulator misses a target the reference meets, or a fast target fails (1);
// a target the program cannot be measured for yet is "n/a", no failure. --simulator: the simulator's column only.
//   tee-validate --sources             every build under content/builds/: each field's source ("sources", docs/formats.md)
//                                      as the list has it (Build::sourceNotes); exit 1 when any is not: a shipped
//                                      build's sources are cited; so is a "sources" that is not an object, a source
//                                      for no field of this program, and a file that is no JSON (one that is JSON
//                                      but no build, a table's data, is passed over). Prints how many carry it.
#include "common/Paths.h"
#include "tee/PathText.h"

#include "tee/Validation.h"

#include <algorithm>
#include <cstdio>
#include <functional>

int main(int argc, char** argv)
{
    tee::tools::Arguments args(argc, argv);
    std::string simFlag, contentFlag;
    bool fast = false, simulatorOnly = false, sourcesOnly = false;
    std::vector<std::string> names;
    while (!args.done())
    {
        if (args.is("--sim"))
        {
            if (!args.value(simFlag))
                return 2;
        }
        else if (args.is("--content"))
        {
            if (!args.value(contentFlag))
                return 2;
        }
        else if (args.is("--fast"))
            fast = true;
        else if (args.is("--simulator"))
            simulatorOnly = true;
        else if (args.is("--sources"))
            sourcesOnly = true;
        else if (args.is("--help") || args.is("-h"))
        {
            std::printf("usage: tee-validate [--sim DIR] [--content DIR] [--fast] [--simulator] [name-or-file ...]\n"
                        "       tee-validate --sources [--sim DIR] [--content DIR]\n");
            return 0;
        }
        else
            names.push_back(args.take());
    }
    const std::filesystem::path sim =
        tee::tools::findDirectory(simFlag, "TEE_SIM_DIR", argv[0], "sim", TEE_SOURCE_SIM_DIR "/..");
    const std::filesystem::path content =
        tee::tools::findDirectory(contentFlag, "TEE_CONTENT_DIR", argv[0], "content", TEE_SOURCE_CONTENT_DIR "/..");
    if (names.empty())
        names = tee::tools::namesIn(content / "validation");
    std::string errors;
    auto compiled = tee::Sim::compile(sim, {}, errors);
    if (!compiled)
    {
        std::fprintf(stderr, "%s", errors.c_str());
        return 1;
    }
    if (sourcesOnly)
    {
        // every shipped build (a .json that is no build, a table's data, is passed over, said by its count)
        std::vector<std::filesystem::path> files;
        for (const auto& e : std::filesystem::recursive_directory_iterator(content / "builds"))
            if (e.is_regular_file() && e.path().extension() == ".json")
                files.push_back(e.path());
        std::sort(files.begin(), files.end());
        int builds = 0, notBuilds = 0, carrying = 0, faults = 0;   // (faults: one a line said)
        for (const std::filesystem::path& f : files)
        {
            const std::string name = tee::pathText(std::filesystem::relative(f, content));
            const auto fault = [&](const std::string& why) {
                ++faults;
                std::printf("%s: %s\n", name.c_str(), why.c_str());
            };
            // the loader's refusal says which: a file that is no JSON is a broken file, not a table's data (X's G3), a
            // fault; JSON whose "format" is not "tee-build" (a table's data beside the builds) is passed over
            tee::Build b(compiled->fields());
            std::vector<std::string> warnings;
            std::string why;
            if (!b.loadFile(f, tee::BuildPart::Whole, warnings, why))
            {
                if (why.find("\"format\" is not") != std::string::npos)
                    ++notBuilds;
                else
                    fault("refused: " + why);
                continue;
            }
            ++builds;
            bool notObject = false;
            for (const std::string& w : warnings)
                notObject = notObject || w.find("\"sources\"") != std::string::npos;
            if (!b.sourcesText().empty() || notObject)
                ++carrying;
            std::vector<std::string> said;
            // "sources" not an object: a load warning, which the gate reads (X's G1)
            for (const std::string& w : warnings)
                if (w.find("\"sources\"") != std::string::npos)
                    said.push_back(w);
            if (const std::string notes = b.sourceNotes(); !notes.empty())
                said.push_back(notes);
            // a shipped source names a field of this program (X's G2: a typo, "engine.boer", is no citation)
            std::string strays;
            for (const auto& [path, s] : b.sources())
                if (path.rfind("spec.", 0) != 0 && b.fieldOf("spec." + path) < 0)
                    strays += (strays.empty() ? "" : ", ") + path;
            if (!strays.empty())
                said.push_back("sources for no field of this program: " + strays);
            for (const std::string& w : said)
                fault(w);
        }
        std::printf("sources: %d builds (%d .json that are no build passed over), %d carrying \"sources\", %d with an "
                    "entry the gate refuses\n",
                    builds, notBuilds, carrying, faults);
        return faults > 0 ? 1 : 0;
    }
    bool failed = false;
    for (const std::string& name : names)
    {
        const std::filesystem::path file = tee::tools::namedFile(content / "validation", name);
        tee::Validation validation;
        if (!tee::Validation::loadFile(file, validation, errors))
        {
            std::fprintf(stderr, "tee-validate: %s\n", errors.c_str());
            return 1;
        }
        // Three columns: every model off (the reference: tee::referenceSettings), the build as it is, every new model
        // on (tee::modelsOnSettings); a column whose build is one already run is not run again (its title says so).
        // --simulator: the build as it is only.
        struct Column
        {
            std::string title;
            std::function<int(tee::Build&)> adjust;
        };
        std::vector<Column> wanted;
        if (simulatorOnly)
            wanted.push_back({"as built", {}});
        else
            wanted = {{"models off", [](tee::Build& b) { return tee::referenceSettings(b); }},
                      {"as built", {}},
                      {"models on", [](tee::Build& b) { return tee::modelsOnSettings(b); }}};
        // the build each column runs: loaded here as runValidation loads it, to tell which are the same
        std::vector<std::uint64_t> hashes;
        std::vector<std::string> titles;
        std::vector<std::vector<tee::ValidationRow>> columns;
        for (const Column& c : wanted)
        {
            tee::Build probe(compiled->fields());
            std::vector<std::string> warnings;
            const std::filesystem::path buildFile =
                validation.build.find('/') != std::string::npos || validation.build.find(".json") != std::string::npos
                    ? (std::filesystem::exists(validation.build) ? std::filesystem::path(validation.build)
                                                                 : content / validation.build)
                    : content / "builds" / (validation.build + ".json");
            if (!validation.build.empty() && !probe.loadFile(buildFile, tee::BuildPart::Whole, warnings, errors))
            {
                std::fprintf(stderr, "tee-validate: %s\n", errors.c_str());
                return 1;
            }
            if (c.adjust)
                c.adjust(probe);
            const std::uint64_t h = probe.hash();
            bool seen = false;
            for (std::size_t k = 0; k < hashes.size(); ++k)
                if (hashes[k] == h)
                {
                    titles[k] += " = " + c.title;
                    seen = true;
                }
            if (seen)
                continue;
            std::vector<tee::ValidationRow> columnRows;
            if (!tee::runValidation(compiled, validation, content, fast, columnRows, errors,
                                    c.adjust ? std::function<void(tee::Build&)>([&](tee::Build& b) { c.adjust(b); })
                                             : std::function<void(tee::Build&)>()))
            {
                std::fprintf(stderr, "tee-validate: %s\n", errors.c_str());
                return 1;
            }
            hashes.push_back(h);
            titles.push_back(c.title);
            columns.push_back(std::move(columnRows));
        }
        const std::string title = tee::pathText(file.stem()) + " (" + validation.build + ")";
        std::printf("%s\n%s\n", title.c_str(), tee::validationColumns(titles, columns).c_str());
        // a fast target that fails in any column fails the run; a column's miss of a target the reference (the first
        // column) meets is a regression and fails it too; the rest is reported
        for (std::size_t c = 0; c < columns.size(); ++c)
            for (std::size_t i = 0; i < columns[c].size(); ++i)
            {
                const tee::ValidationRow& r = columns[c][i];
                const bool referenceMeets =
                    c > 0 && i < columns[0].size() && columns[0][i].measured && columns[0][i].pass && !simulatorOnly;
                failed = failed || (r.measured && !r.pass && (r.target->fast || referenceMeets)) || !r.invariant.empty();
            }
    }
    return failed ? 1 : 0;
}
