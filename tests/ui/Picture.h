// tests/ui/Picture.h: how a case writes a picture. TEE_PICTURE(what, path) makes the folder the picture goes to, writes it,
// and fails the case when it is not there after: `what` is a funkgui::Image or a funkgui::HeadlessHost, whose last frame is
// drawn at 1 (TEE_DRAW it first: Frames.h). A case never leans on another having made out/ui: ctest starts the entries in
// any order, and ui.build.reverse, first on a clean tree, failed ten checks of a case for a folder nobody had made (23 Dec);
// three more lost their pictures there and said ok. ui.frames.checked holds that no case writes a host's picture otherwise.
#pragma once

#include "Frames.h"
#include "Png.h"

#include <filesystem>
#include <string>

namespace tee::test
{
    inline bool pictureAt(const funkgui::Image& image, const std::string& path) { return writePng(image, path); }
    inline bool pictureAt(const funkgui::HeadlessHost& host, const std::string& path)
    {
        makeFolderOf(path);
        return host.writePng(path.c_str(), 1);
    }

    template <class What>
    void picture(const What& what, const std::string& path, const char* file, int line)
    {
        if (!pictureAt(what, path))
            frameFailed(file, line, "no picture written: " + path);
    }
}

#define TEE_PICTURE(what, path) ::tee::test::picture((what), (path), __FILE__, __LINE__)
