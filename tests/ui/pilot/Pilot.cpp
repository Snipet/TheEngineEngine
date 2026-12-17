// tests/ui/pilot/Pilot.cpp: tee-pilot, the GARAGE pilot's comparison tool (card UI-P1c; docs/plan/fg-funkgui-029.md,
// UI-P1, step 4; docs/plan/fg-phase2-proposal.md 4.2 rows "A frame", "At rest" and "The look"). Built with the tests,
// run by hand; it writes under out/pilot/ (never committed):
//
//   tee-pilot contact [--out DIR]   the contact sheet: GARAGE OLD (the frame's default slot) beside NEW (the pilot, when
//                                   one is registered: pilot.h) inside the real AppFrame, at 1100 x 700 (the smallest
//                                   frame: its stage is 696 px wide, where today's bar wraps to two lines) and
//                                   1600 x 1000, densities 1 and 2, graphite and paper, in six states (at rest; a card
//                                   chosen; text in search; compare; the load question open; hover help showing); and
//                                   NEW three ways (the shared sheet; FunkGui's default component look; labels in
//                                   Inter). One PNG a pair (or a three), and index.html, captioned, top to bottom.
//   tee-pilot timings [--out DIR]   a frame's cost by the proposal's appendix B: old and new, alone on a HeadlessHost
//                                   and inside AppFrame, at 1100 x 700 and 1600 x 1000, density 2, with a library of
//                                   170 builds and of 400: tick+draw at rest, hover, a card chosen, a key in search, a
//                                   full rebuild (the old one: a relayout, it has no build step), medians and p90 (ms);
//                                   the View's ViewStats; frames drawn in 300 idle ticks in the frame. timings.md.
//   tee-pilot all                   both.
//   --out DIR                       another folder; --only TEXT: only the pictures whose file name holds TEXT
//                                   ("-help", "1100x700-d2-paper").
//   tee-pilot smoke                 one pair and a few timings into out/pilot/smoke/ (ctest ui.pilot.smoke: the tool
//                                   still runs; it fails on a frame FunkGui refused, a key ignored, a state not reached).
//
// Both GARAGEs are driven the same way, by what a person sees: an accessible item's title (a card by its build's name,
// "Search", "COMPARE", "LOAD THIS BUILD"), so the one script serves the old Board and the new View.
// Pictures are FunkGui's software rasteriser's (no GPU here); timings are this machine's (say which when quoting them).
#include "Frames.h"
#include "HostKeys.h"
#include "Png.h"
#include "pilot/Pilot.h"

#include "app/AppFrame.h"
#include "app/Demo.h"
#include "app/Sheet.h"
#include "app/Workspace.h"
#include "kit/gui/ProseFace.h"
#include "views/garage/DemoLibrary.h"
#include "views/garage/GarageWorkspace.h"

#include <funkgui/canvas/SoftRaster.h>
#if TEE_PILOT_ZLIB
#include <zlib.h>
#endif
#include <funkgui/text/FontService.h>
#include <funkgui/ui/View.h>

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace
{
    namespace fs = std::filesystem;
    namespace garage = tee::ui::garage;
    namespace sheet = tee::ui::sheet;
    using tee::ui::AppFrame;
    using tee::ui::Workspace;

    int g_faults = 0;
    std::string g_only;   // --only TEXT: only the pictures whose file name holds TEXT
    void fault(const std::string& what)
    {
        ++g_faults;
        std::fprintf(stderr, "  FAULT %s\n", what.c_str());
    }

    // ---- a library of N builds: the demo's, repeated under new names (the count is what a frame's cost follows) --------
    class CountLibrary final : public garage::Library
    {
    public:
        CountLibrary(tee::ui::FieldDoc& doc, int n) : demo_(doc), n_(n) {}
        const std::vector<garage::BuildSummary>& builds() const override
        {
            if (seen_ != demo_.revision() || all_.empty())
            {
                seen_ = demo_.revision();
                all_.clear();
                const auto& base = demo_.builds();
                for (int k = 0; k < n_ && !base.empty(); ++k)
                {
                    garage::BuildSummary b = base[static_cast<std::size_t>(k) % base.size()];
                    const int round = k / static_cast<int>(base.size());
                    if (round > 0)
                    {
                        b.id += "#" + std::to_string(round);
                        b.name += " " + std::to_string(round + 1);
                        b.current = false;
                    }
                    all_.push_back(std::move(b));
                }
            }
            return all_;
        }
        std::uint64_t revision() const override { return demo_.revision(); }
        void tick(float dt) override { demo_.tick(dt); }
        bool load(const std::string& id, garage::Part part, std::string& error) override { return demo_.load(base(id), part, error); }
        bool save(std::string& error) override { return demo_.save(error); }
        bool saveAs(const std::string& name, std::string& error) override { return demo_.saveAs(name, error); }
        bool duplicate(const std::string& id, std::string& newId, std::string& error) override
        {
            return demo_.duplicate(base(id), newId, error);
        }
        bool remove(const std::string& id, std::string& error) override { return demo_.remove(base(id), error); }
        bool revert(std::string& error) override { return demo_.revert(error); }
        bool unsaved() const override { return demo_.unsaved(); }
        std::string notes() const override { return demo_.notes(); }
        void setNotes(const std::string& text) override { demo_.setNotes(text); }

    private:
        static std::string base(const std::string& id) { return id.substr(0, id.find('#')); }
        garage::DemoLibrary demo_;
        int n_;
        mutable std::uint64_t seen_ = ~0ull;
        mutable std::vector<garage::BuildSummary> all_;
    };

    // ---- what is compared --------------------------------------------------------------------------------------------
    enum class Kind { old, now };   // now: the pilot (NEW)
    struct Variant
    {
        Kind kind = Kind::old;
        sheet::Options look{};
        const char* name = "OLD";
    };
    const Variant kOld{ Kind::old, {}, "OLD (today's GARAGE)" };
    const Variant kNew{ Kind::now, {}, "NEW (the pilot, the shared sheet)" };
    const Variant kNewDefault{ Kind::now, { sheet::ComponentLook::funkgui, sheet::LabelFace::bundled }, "NEW, FunkGui's default component look" };
    const Variant kNewInter{ Kind::now, { sheet::ComponentLook::ours, sheet::LabelFace::inter }, "NEW, labels in Inter" };

    tee::ui::WorkspaceFactory factoryOf(Kind k) { return k == Kind::old ? tee::ui::makeGarageWorkspace : tee::test::pilot::newGarage(); }

    // ---- a frame over the demo (tests/ui/views/FrameTests.cpp's FrameRig, cut to what GARAGE asks of it) ----------------
    struct FrameRig
    {
        tee::ui::DemoRig demo{ 4.6, tee::ui::DemoHooks::of({ "garage" }) };
        std::unique_ptr<garage::Library> lib;
        std::string name = "Demo V8";
        std::unique_ptr<Workspace> alone;   // the workspace alone (no frame)
        std::unique_ptr<AppFrame> frame;
        std::unique_ptr<funkgui::HeadlessHost> host;

        // `inFrame` false: the workspace alone on the host, at the frame's stage. `builds` 0: the demo's own library.
        FrameRig(const Variant& v, int w, int h, float dpi, int theme, bool inFrame, int builds = 0)
        {
            demo.engine.hold(true);
            sheet::setOptions(v.look);
            sheet::follow(theme);
            if (builds > 0)
            {
                lib = std::make_unique<CountLibrary>(demo.doc, builds);
                demo.ctx.library = lib.get();
            }
            const tee::ui::WorkspaceFactory make = factoryOf(v.kind);
            if (!inFrame)
            {
                alone = make(demo.ctx);
                host = std::make_unique<funkgui::HeadlessHost>(*alone, theme, dpi);
                host->resize(w, h);
                alone->place(AppFrame::stageFor(w, h));
                host->tick(90);
                return;
            }
            tee::ui::FrameServices s;
            s.app = demo.app;
            s.buildName = [this] { return name; };
            s.rename = [this](const std::string& n) { name = n; return true; };
            s.undo = [this] { demo.doc.undo(); };
            s.redo = [this] { demo.doc.redo(); };
            s.unsaved = [this] { return demo.doc.canUndo(); };
            s.simLoad = [] { return 0.23f; };
            s.simLoadPeak = [] { return 0.31f; };
            std::vector<tee::ui::WorkspaceSlot> slots = tee::ui::defaultSlots();
            for (tee::ui::WorkspaceSlot& sl : slots)
                if (sl.id == "garage")
                    sl.make = make;
            frame = std::make_unique<AppFrame>(demo.doc, demo.units, demo.engine, std::move(s), &demo.engine, &demo.engine,
                                               std::move(slots), w, h);
            if (builds > 0)
                frame->setLibrary(lib.get());
            host = std::make_unique<funkgui::HeadlessHost>(*frame, theme, dpi);
            host->tick(60);
            const int g = frame->find("garage");
            if (g < 0)
                fault("no GARAGE in the frame");
            else
            {
                frame->show(g);
                host->tick(60);
            }
        }
        Workspace& ws() const { return alone ? *alone : frame->current(); }
        funkgui::ui::View* view() const { return dynamic_cast<funkgui::ui::View*>(ws().innerPanel()); }
        void settle() { host->tick(90); }

        // The accessible item titled `title` (case ignored), shown, a control before a static text (a field's caption
        // "SEARCH" beside the field "Search"); an empty rect when none.
        funkgui::Rect find(const std::string& title) const
        {
            const auto lower = [](std::string s) {
                for (char& ch : s)
                    ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
                return s;
            };
            const std::string want = lower(title);
            funkgui::Rect text{};
            for (const funkgui::A11yItem& it : host->accessibility())
                if (lower(it.title) == want && it.visible && !it.bounds.isEmpty())
                {
                    if (it.role != funkgui::A11yRole::staticText)
                        return it.bounds;
                    if (text.isEmpty())
                        text = it.bounds;
                }
            return text;
        }
        // The value of the accessible item titled `title` (a field's text); "(none)" when there is none.
        std::string valueOf(const std::string& title) const
        {
            for (const funkgui::A11yItem& it : host->accessibility())
                if (it.role != funkgui::A11yRole::staticText && (it.title == title || (it.title.size() == title.size()
                                          && std::equal(it.title.begin(), it.title.end(), title.begin(), [](char a, char b) {
                                                 return std::tolower(static_cast<unsigned char>(a)) == std::tolower(static_cast<unsigned char>(b));
                                             }))))
                    return it.value;
            return "(none)";
        }
        bool press(const std::string& title)
        {
            const funkgui::Rect r = find(title);
            if (r.isEmpty())
                return false;
            host->click(r.centreX(), r.centreY());
            settle();
            return true;
        }
        // The builds' names whose cards are shown (by the accessible items), in the library's order.
        std::vector<std::string> cards() const
        {
            std::vector<std::string> out;
            const garage::Library* l = lib ? lib.get() : nullptr;
            std::vector<std::string> names;
            if (l != nullptr)
                for (const auto& b : l->builds())
                    names.push_back(b.name);
            else if (auto* g = dynamic_cast<tee::ui::GarageWorkspace*>(&ws()))
                for (const auto& b : g->library().builds())
                    names.push_back(b.name);
            else
                names = { "Street V8", "Hot Six", "Track Tune" };
            for (const std::string& n : names)
                if (!find(n).isEmpty())
                    out.push_back(n);
            return out;
        }
    };

    // ---- the states a person sees ------------------------------------------------------------------------------------
    struct State
    {
        const char* id;
        const char* words;
    };
    const State kStates[] = {
        { "rest", "at rest" },
        { "chosen", "a card chosen (Hot Six)" },
        { "search", "\"V8\" typed in search" },
        { "compare", "compare: the current build and Hot Six" },
        { "ask", "the load question open (LOAD THIS BUILD over unsaved changes)" },
        { "help", "hover help showing (the pointer resting on the sort button POWER)" },
    };

    // Brings the rig to the state; "" when reached, else what failed.
    std::string reach(FrameRig& r, const std::string& state)
    {
        r.host->move(5000.0f, 5000.0f);
        r.settle();
        if (state == "rest")
            return {};
        if (state == "help")
        {
            // the sort button POWER (the old GARAGE's cards have no hover help of their own; its buttons do)
            const funkgui::Rect c = r.find("POWER");
            if (c.isEmpty())
                return "no button POWER";
            r.host->moveTo(c.centreX(), c.centreY(), 2);
            r.host->tick(150);   // 2.5 s: past either dwell
            return {};
        }
        if (state == "search")
        {
            const funkgui::Rect s = r.find("Search");
            if (s.isEmpty())
                return "no Search field";
            r.host->click(s.centreX(), s.centreY());
            const std::string why = tee::test::typeText(*r.host, "V8");
            r.settle();
            if (!why.empty())
                return why;
            const std::string now = r.valueOf("Search");
            return now == "V8" ? std::string() : "typed V8, the field reads \"" + now + "\"";
        }
        if (state == "ask")
        {
            const int f = r.demo.doc.find("exhaust.muffler");
            r.demo.doc.beginGesture();
            r.demo.doc.set(f, 0.9);
            r.demo.doc.endGesture();
            r.settle();
        }
        if (!r.press("Hot Six"))
            return "no card Hot Six";
        if (state == "chosen")
            return {};
        if (state == "compare")
            return r.press("COMPARE") ? std::string() : "no COMPARE";
        if (state == "ask")
            return r.press("LOAD THIS BUILD") ? std::string() : "no LOAD THIS BUILD";
        return "no state " + state;
    }

    // ---- pictures ----------------------------------------------------------------------------------------------------
    funkgui::Image shot(FrameRig& r)
    {
        const funkgui::PrimList& frame = TEE_DRAW(*r.host);
        return funkgui::rasterise(frame, funkgui::FontService::get().atlas(), 1);
    }
    // Images side by side, `gap` px of the page's grey between them; a missing one is a grey box of the first's size.
    funkgui::Image beside(const std::vector<funkgui::Image>& ims, int gap = 24)
    {
        int w = 0, h = 0;
        for (const auto& im : ims)
        {
            w += im.w;
            h = std::max(h, im.h);
        }
        w += gap * static_cast<int>(ims.size() - 1);
        funkgui::Image out;
        out.w = w;
        out.h = h;
        out.rgba.assign(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * 4, 0x80);
        for (std::size_t i = 3; i < out.rgba.size(); i += 4)
            out.rgba[i] = 0xFF;
        int x0 = 0;
        for (const auto& im : ims)
        {
            for (int y = 0; y < im.h; ++y)
                std::copy_n(im.rgba.begin() + static_cast<std::ptrdiff_t>(y) * im.w * 4, im.w * 4,
                            out.rgba.begin() + (static_cast<std::ptrdiff_t>(y) * w + x0) * 4);
            x0 += im.w + gap;
        }
        return out;
    }
    funkgui::Image grey(int w, int h)
    {
        funkgui::Image im;
        im.w = w;
        im.h = h;
        im.rgba.assign(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * 4, 0x60);
        for (std::size_t i = 3; i < im.rgba.size(); i += 4)
            im.rgba[i] = 0xFF;
        return im;
    }

    // A PNG of the picture, exact pixels: with zlib (found at configure: TEE_PILOT_ZLIB), RGB, each row filtered by
    // "Sub" and deflated (a pair at 1100 x 700 is about 150 kB instead of 6 MB); without it, tests/ui/Png.h's stored
    // (uncompressed) blocks, as the view tests write.
    bool savePng(const funkgui::Image& img, const std::string& path)
    {
#if TEE_PILOT_ZLIB
        const std::size_t w = static_cast<std::size_t>(img.w), h = static_cast<std::size_t>(img.h);
        if (w == 0 || h == 0 || img.rgba.size() != w * h * 4)
            return false;
        std::vector<uint8_t> raw;
        raw.reserve((w * 3 + 1) * h);
        for (std::size_t y = 0; y < h; ++y)
        {
            raw.push_back(1);   // Sub: each byte less the same channel of the pixel at its left
            const uint8_t* row = img.rgba.data() + y * w * 4;
            for (std::size_t x = 0; x < w; ++x)
                for (std::size_t ch = 0; ch < 3; ++ch)
                    raw.push_back(static_cast<uint8_t>(row[x * 4 + ch] - (x > 0 ? row[(x - 1) * 4 + ch] : 0)));
        }
        uLongf zn = compressBound(static_cast<uLong>(raw.size()));
        std::vector<uint8_t> z(zn);
        if (compress2(z.data(), &zn, raw.data(), static_cast<uLong>(raw.size()), 6) != Z_OK)
            return false;
        z.resize(zn);
        const auto be32 = [](std::vector<uint8_t>& out, uint32_t v) {
            for (int sh = 24; sh >= 0; sh -= 8)
                out.push_back(static_cast<uint8_t>(v >> sh));
        };
        std::vector<uint8_t> file{ 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
        const auto chunk = [&](const char* type, const std::vector<uint8_t>& body) {
            be32(file, static_cast<uint32_t>(body.size()));
            const std::size_t from = file.size();
            file.insert(file.end(), type, type + 4);
            file.insert(file.end(), body.begin(), body.end());
            be32(file, tee::test::crc32(file.data() + from, file.size() - from));
        };
        std::vector<uint8_t> head;
        be32(head, static_cast<uint32_t>(w));
        be32(head, static_cast<uint32_t>(h));
        head.insert(head.end(), { 8, 2, 0, 0, 0 });   // 8 bits a channel, RGB, deflate, adaptive filters, no interlace
        chunk("IHDR", head);
        chunk("IDAT", z);
        chunk("IEND", {});
        std::FILE* f = std::fopen(path.c_str(), "wb");
        if (f == nullptr)
            return false;
        const bool written = std::fwrite(file.data(), 1, file.size(), f) == file.size();
        return std::fclose(f) == 0 && written;
#else
        return tee::test::writePng(img, path);
#endif
    }

    struct Entry
    {
        std::string file, caption;
    };
    struct Size
    {
        int w, h;
        const char* words;
    };
    const Size kSizes[] = { { 1100, 700, "1100 x 700 (the smallest frame: the narrow case, a 696-px stage)" },
                            { 1600, 1000, "1600 x 1000" } };

    // One picture of a variant in a state; a grey box (and a note) when it cannot be made.
    funkgui::Image picture(const Variant& v, const Size& s, float dpi, int theme, const State& st, std::string& note)
    {
        if (v.kind == Kind::now && factoryOf(Kind::now) == nullptr)
        {
            note += " NEW: no pilot registered yet.";
            return grey(static_cast<int>(s.w * dpi), static_cast<int>(s.h * dpi));
        }
        FrameRig r(v, s.w, s.h, dpi, theme, true);
        const std::string why = reach(r, st.id);
        if (!why.empty())
        {
            note += std::string(" ") + (v.kind == Kind::old ? "OLD" : "NEW") + ": " + why + ".";
            if (v.kind == Kind::old)
                fault(std::string(st.id) + ": " + why);
        }
        if (r.host->log.keysIgnored != 0)
            fault(std::string(st.id) + ": keys ignored");
        return shot(r);
    }

    void writeIndex(const fs::path& dir, const std::vector<Entry>& entries, const std::string& title)
    {
        std::ofstream o(dir / "index.html", std::ios::trunc);
        o << "<!doctype html><meta charset=\"utf-8\"><title>" << title << "</title>\n"
          << "<style>body{font:14px/1.4 system-ui,sans-serif;background:#222;color:#ddd;margin:16px}"
             "figure{margin:0 0 32px}img{max-width:100%;border:1px solid #444}figcaption{margin:6px 0}</style>\n"
          << "<h1>" << title << "</h1>\n<p>Left: OLD, today's GARAGE (the default slot). Right: NEW, the pilot. "
             "Inside the real AppFrame; pictures by FunkGui's software rasteriser (no GPU), exact pixels (PNG). Written "
             "by tee-pilot contact; never committed. Density 1 first, then density 2.</p>\n<p>The duplicates the owner settles (one token each, GARAGE's value):</p><ul>\n";
        for (const sheet::Duplicate& d : sheet::duplicates())
            o << "<li><b>" << d.token << "</b>: " << d.kept << "; beside it: " << d.other << "</li>\n";
        o << "</ul>\n";
        for (const Entry& e : entries)
            o << "<figure><figcaption>" << e.caption << "</figcaption><img src=\"" << e.file << "\" loading=\"lazy\"></figure>\n";
    }

    int contact(const fs::path& dir, bool smoke)
    {
        fs::create_directories(dir);
        if (g_only.empty())   // a whole sheet: the pictures of an earlier run go first (they may be the stored kind)
            for (const fs::directory_entry& e : fs::directory_iterator(dir))
                if (e.path().extension() == ".png"
                    && (e.path().filename().string().rfind("pair-", 0) == 0 || e.path().filename().string().rfind("new3-", 0) == 0))
                    fs::remove(e.path());
        std::vector<Entry> entries;
        const auto save = [&](const funkgui::Image& im, const std::string& file, const std::string& caption) {
            if (!savePng(im, (dir / file).string()))
                fault("could not write " + (dir / file).string());
            entries.push_back({ file, caption });
            std::printf("  %s\n", file.c_str());
        };
        // OLD beside NEW
        for (const float dpi : { 1.0f, 2.0f })   // density 1 first: the pictures a person reads at a glance
            for (const Size& s : kSizes)
                for (int theme = 0; theme < funkgui::Theme::kCount; ++theme)
                    for (const State& st : kStates)
                    {
                        if (smoke && (s.w != 1100 || dpi != 1.0f || theme != 0 || std::string(st.id) != "rest"))
                            continue;
                        char file[96];
                        std::snprintf(file, sizeof file, "pair-%dx%d-d%d-%s-%s.png", s.w, s.h, static_cast<int>(dpi),
                                      theme == 0 ? "graphite" : "paper", st.id);
                        if (std::string(file).find(g_only) == std::string::npos)
                            continue;
                        std::string note;
                        const funkgui::Image a = picture(kOld, s, dpi, theme, st, note);
                        const funkgui::Image b = picture(kNew, s, dpi, theme, st, note);
                        save(beside({ a, b }), file,
                             std::string("<b>") + st.words + "</b>: " + s.words + ", density " + std::to_string(static_cast<int>(dpi))
                                 + ", " + funkgui::Theme::name(theme) + ". OLD | NEW." + note);
                    }
        // NEW three ways
        if (!smoke)
            for (const Size& s : kSizes)
                for (int theme = 0; theme < funkgui::Theme::kCount; ++theme)
                    for (const State& st : kStates)
                    {
                        char file[96];
                        std::snprintf(file, sizeof file, "new3-%dx%d-d2-%s-%s.png", s.w, s.h, theme == 0 ? "graphite" : "paper", st.id);
                        if (std::string(file).find(g_only) == std::string::npos)
                            continue;
                        std::string note;
                        std::vector<funkgui::Image> three;
                        for (const Variant* v : { &kNew, &kNewDefault, &kNewInter })
                            three.push_back(picture(*v, s, 2.0f, theme, st, note));
                        save(beside(three), file,
                             std::string("<b>NEW three ways, ") + st.words + "</b>: " + s.words + ", density 2, "
                                 + funkgui::Theme::name(theme) + ". The shared sheet | FunkGui's default component look | "
                                   "labels and buttons in Inter." + note);
                    }
        sheet::setOptions({});
        writeIndex(dir, entries, "GARAGE pilot: the contact sheet");
        std::printf("contact sheet: %s (%zu pictures)\n", (dir / "index.html").string().c_str(), entries.size());
        return 0;
    }

    // ---- timings (appendix B) ----------------------------------------------------------------------------------------
    struct Stat
    {
        double median = 0.0, p90 = 0.0;
        int n = 0;
    };
    Stat timed(int n, const std::function<void(int)>& f)
    {
        std::vector<double> ms;
        ms.reserve(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i)
        {
            const auto t0 = std::chrono::steady_clock::now();
            f(i);
            ms.push_back(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
        }
        std::sort(ms.begin(), ms.end());
        Stat s;
        s.n = n;
        if (n > 0)
        {
            s.median = ms[static_cast<std::size_t>(n / 2)];
            s.p90 = ms[std::min(ms.size() - 1, static_cast<std::size_t>(n * 9 / 10))];
        }
        return s;
    }
    std::string cell(const Stat& s)
    {
        if (s.n == 0)
            return "-";
        char b[48];
        std::snprintf(b, sizeof b, "%.3f (%.3f)", s.median, s.p90);
        return b;
    }

    struct Row
    {
        std::string what;
        Stat rest, hover, chosen, key, rebuild;
        std::string stats;   // ViewStats, or the old one's note
        int idleDrawn = -1;  // frames drawn in 300 idle ticks (inside the frame), at rest
        int idleFocused = -1;  // the same with the search field focused
    };

    // Frames the frame asks to draw (needsDraw) in 300 idle ticks, the pointer away.
    int idleFrames(FrameRig& r)
    {
        r.host->move(5000.0f, 5000.0f);
        r.settle();
        TEE_DRAW(*r.host);
        int drawn = 0;
        for (int i = 0; i < 300; ++i)
        {
            r.host->tick(1);
            if (r.frame->needsDraw())
            {
                ++drawn;
                TEE_DRAW(*r.host);
            }
        }
        return drawn;
    }

    Row measure(const Variant& v, int w, int h, bool inFrame, int builds, int n)
    {
        Row row;
        char what[128];
        std::snprintf(what, sizeof what, "%s | %s | %d x %d | %d builds", v.kind == Kind::old ? "old" : "new",
                      inFrame ? "AppFrame" : "alone", w, h, builds);
        row.what = what;
        FrameRig r(v, w, h, 2.0f, 0, inFrame, builds);
        funkgui::HeadlessHost& host = *r.host;
        const auto frame = [&] {
            host.tick(1);
            TEE_DRAW(host);
        };
        frame();
        if (inFrame)
            row.idleDrawn = idleFrames(r);   // at rest, nothing focused
        row.rest = timed(n * 2, [&](int) { frame(); });
        const std::vector<std::string> cards = r.cards();
        if (cards.size() >= 2)
        {
            const funkgui::Rect a = r.find(cards[0]), b = r.find(cards[1]);
            row.hover = timed(n, [&](int i) {
                const funkgui::Rect& c = i % 2 == 0 ? a : b;
                host.move(c.centreX(), c.centreY());
                frame();
            });
            host.move(5000.0f, 5000.0f);
            r.settle();
            row.chosen = timed(n, [&](int i) {
                const funkgui::Rect& c = i % 2 == 0 ? a : b;
                host.click(c.centreX(), c.centreY());
                frame();
            });
        }
        else
            fault(row.what + ": fewer than two cards found");
        r.settle();
        const funkgui::Rect s = r.find("Search");
        if (!s.isEmpty())
        {
            host.click(s.centreX(), s.centreY());
            r.settle();
            const std::string before = r.valueOf("Search");
            host.type("v");
            r.settle();
            if (r.valueOf("Search") != before + "v")
                fault(row.what + ": a letter typed in search did not reach the field (it reads \"" + r.valueOf("Search") + "\")");
            host.keys("backspace");
            r.settle();
            row.key = timed(n, [&](int i) {
                if (i % 2 == 0)
                    host.type("v");
                else
                    host.keys("backspace");
                frame();
            });
            if (inFrame)
                row.idleFocused = idleFrames(r);   // the search field focused (a caret may blink)
            host.keys("escape");
            r.settle();
        }
        else
            fault(row.what + ": no Search field");
        funkgui::ui::View* view = r.view();
        if (view != nullptr)
            row.rebuild = timed(n, [&](int) {
                view->invalidate();
                frame();
            });
        else
        {
            Workspace& ws = r.ws();
            const funkgui::Rect stage = inFrame ? AppFrame::stageFor(w, h) : AppFrame::stageFor(w, h);
            row.rebuild = timed(n, [&](int) {
                ws.place(stage);   // the old one has no build: its relayout stands in
                frame();
            });
        }
        if (view != nullptr)
        {
            const funkgui::ui::ViewStats& st = view->stats();
            char b[160];
            std::snprintf(b, sizeof b, "builds %llu, restyles %llu, layouts %llu, draws %llu, nodes %u",
                          static_cast<unsigned long long>(st.builds), static_cast<unsigned long long>(st.restyles),
                          static_cast<unsigned long long>(st.layouts), static_cast<unsigned long long>(st.draws), st.nodes);
            row.stats = b;
        }
        else
            row.stats = "(a Board: no ViewStats)";
        if (host.log.keysIgnored != 0)
            fault(row.what + ": keys ignored");
        return row;
    }

    int timings(const fs::path& dir, bool smoke)
    {
        fs::create_directories(dir);
        std::vector<Row> rows;
        const int n = smoke ? 5 : 100;
        for (const Variant* v : { &kOld, &kNew })
        {
            if (v->kind == Kind::now && factoryOf(Kind::now) == nullptr)
                continue;
            for (const bool inFrame : { false, true })
                for (const Size& s : kSizes)
                    for (const int builds : { 170, 400 })
                    {
                        if (smoke && (s.w != 1100 || builds != 170))
                            continue;
                        rows.push_back(measure(*v, s.w, s.h, inFrame, builds, n));
                        std::printf("  %s\n", rows.back().what.c_str());
                    }
        }
        sheet::setOptions({});
        std::ofstream o(dir / "timings.md", std::ios::trunc);
        o << "# GARAGE pilot: a frame's cost (tee-pilot timings)\n\n"
          << "Appendix B's method: HeadlessHost at density 2, graphite; each cell the median (p90) in ms of " << n
          << " frames (at rest " << 2 * n << "), steady_clock around the input, `tick(1)` and the draw. hover: the pointer "
             "between two cards; chosen: a click on one card, then the other; key: a letter typed in search, then "
             "backspace; rebuild: `View::invalidate()` (the old one has no build: `place(stage)`, a relayout). "
             "The library: the demo's builds repeated to the count. ";
        o << (factoryOf(Kind::now) == nullptr ? "**NEW: no pilot registered in this build; OLD only.**\n\n" : "\n\n");
        o << "| variant | placement | window | library | at rest | hover | chosen | key | rebuild | idle: drawn in 300 ticks | idle, search focused | ViewStats |\n"
          << "|---|---|---|---|---|---|---|---|---|---|---|---|\n";
        for (const Row& r : rows)
            o << "| " << r.what << " | " << cell(r.rest) << " | " << cell(r.hover) << " | " << cell(r.chosen) << " | "
              << cell(r.key) << " | " << cell(r.rebuild) << " | " << (r.idleDrawn < 0 ? std::string("-") : std::to_string(r.idleDrawn))
              << " | " << (r.idleFocused < 0 ? std::string("-") : std::to_string(r.idleFocused)) << " | " << r.stats << " |\n";
        std::printf("timings: %s\n", (dir / "timings.md").string().c_str());
        for (const Row& r : rows)
            if (r.idleDrawn > 0)
                fault(r.what + ": drew " + std::to_string(r.idleDrawn) + " frames in 300 idle ticks");
        return 0;
    }
}

void tee::test::frameFailed(const char* file, int line, const std::string& what)
{
    fault(std::string(file) + ":" + std::to_string(line) + ": " + what);
}

int main(int argc, char** argv)
{
    std::string cmd = argc > 1 ? argv[1] : "";
    fs::path out = TEE_PILOT_OUT_DIR;
    for (int i = 2; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--out")
            out = argv[i + 1];
        else if (std::string(argv[i]) == "--only")
            g_only = argv[i + 1];
    if (cmd != "contact" && cmd != "timings" && cmd != "all" && cmd != "smoke")
    {
        std::fprintf(stderr, "usage: tee-pilot contact|timings|all|smoke [--out DIR] [--only TEXT: pictures whose file name holds it]   (default DIR: %s)\n", TEE_PILOT_OUT_DIR);
        return 2;
    }
    tee::ui::prose::face();   // the prose faces first, in every process (D-6)
    std::printf("NEW GARAGE: %s\n", tee::test::pilot::newGarage() != nullptr ? "registered" : "not registered (OLD only)");
    const bool smoke = cmd == "smoke";
    if (smoke)
        out /= "smoke";
    if (cmd == "contact" || cmd == "all" || smoke)
        contact(out, smoke);
    if (cmd == "timings" || cmd == "all" || smoke)
        timings(out, smoke);
    sheet::uninstall();
    if (g_faults != 0)
        std::fprintf(stderr, "%d fault(s)\n", g_faults);
    return g_faults == 0 ? 0 : 1;
}
