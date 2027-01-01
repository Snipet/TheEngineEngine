// tests/ui/build/ShippedBuilds.h: which files under content/builds a walk over the shipped builds means. The combo builds
// (content/builds/combo: the combinations' pack, and the findings kept for their faults) are left out of it.
#pragma once

#include <algorithm>
#include <filesystem>
#include <string>

namespace tee::test::build
{
    // `path` as the platform writes it: Windows with backslashes, where a search for "/combo" found nothing and took them in.
    inline bool ofCombo(std::string path)
    {
        std::replace(path.begin(), path.end(), '\\', '/');
        return ("/" + path).find("/combo/") != std::string::npos;
    }
    // A build's file under `builds`, and no combo's. By its place under it: a checkout's own folder may be called anything.
    inline bool shippedBuild(const std::filesystem::path& file, const std::filesystem::path& builds)
    {
        return file.extension() == ".json" && !ofCombo(file.lexically_relative(builds).string());
    }
}
