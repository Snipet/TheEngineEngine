// tests/ui/GoldenWords.h: what a frame says, for a golden that differs (tee-view-tests and tee-ui-tests). A golden holds a
// hash of its text and no word of it, so a difference alone does not tell which figure changed (IE-3, 22 Dec: one digit on
// CI's macOS and Windows).
#pragma once

#include "TextInk.h"

#include <funkgui/canvas/Fingerprint.h>

#include <filesystem>
#include <fstream>
#include <set>
#include <string>

namespace tee::test
{
    // One word a line: x, its baseline and its right edge in px, its size and weight, FunkGui's own fingerprint of its glyphs alone,
    // and its text. Then each glyph that TextInk.h reads as none (all but clear, clipped away, another face's), and the text runs (the
    // chat's face) as one line. Every primitive of the text's hash is in some line's fingerprint: what moves the hash moves a line.
    inline std::string goldenWords(const funkgui::PrimList& frame)
    {
        std::string out;
        char line[200];
        const auto print = [](const funkgui::PrimList& some) { return static_cast<unsigned long long>(funkgui::fingerprint(some).text) & 0xffffffffull; };
        std::set<std::size_t> read;
        for (const InkWord& w : inkWords(frame))
        {
            funkgui::PrimList own;
            for (const Ink& g : w.ink)
            {
                read.insert(g.at);
                own.prims.push_back(frame.prims[g.at]);
            }
            std::snprintf(line, sizeof line, "%9.3f %9.3f %9.3f  %6.2f %6.3f  %08llx  ", static_cast<double>(w.x0), static_cast<double>(w.baseline),
                          static_cast<double>(w.x1), static_cast<double>(w.size), static_cast<double>(own.prims.front().d1[0]), print(own));
            out += line + w.text + "\n";
        }
        for (std::size_t i = 0; i < frame.prims.size(); ++i)
        {
            const funkgui::Prim& p = frame.prims[i];
            if (primKind(p) != static_cast<int>(funkgui::PrimKind::text) || read.count(i) != 0)
                continue;
            funkgui::PrimList own;
            own.prims.push_back(p);
            std::snprintf(line, sizeof line, "%9.3f %9.3f %9.3f  (a glyph not read)  %08llx\n", static_cast<double>(p.x0), static_cast<double>(p.y1),
                          static_cast<double>(p.x1), print(own));
            out += line;
        }
        if (!frame.textRuns.empty())
        {
            funkgui::PrimList own = frame;
            own.prims.clear();
            std::snprintf(line, sizeof line, "%zu text runs, their letters not read  %08llx\n", frame.textRuns.size(), print(own));
            out += line;
        }
        return out;
    }

    // Writes them to `file` on every run, so that two machines' can be set against each other (CI keeps both), and returns what a
    // failure says of them: nothing when the text's hash is the golden's.
    inline std::string goldenWordsSaid(const funkgui::PrimList& frame, const std::string& golden, const std::string& now, const std::filesystem::path& file)
    {
        const std::string words = goldenWords(frame);
        std::ofstream(file, std::ios::binary | std::ios::trunc) << words;
        const auto hash = [](const std::string& of) {
            const std::size_t at = of.find("\ntext ");
            return at == std::string::npos ? std::string() : of.substr(at + 1, of.find('\n', at + 1) - at - 1);
        };
        return hash(golden) == hash(now) ? std::string() : "\n--- its words now, each after its x, baseline, right edge, size, weight and glyphs' hash (also " + file.string() + ")\n" + words;
    }
}
