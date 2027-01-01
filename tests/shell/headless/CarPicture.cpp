// tests/shell/headless/CarPicture.cpp: shell.headless.car: a picture of CAR is of the build as it is, taken by the real tee-headless (VER-E's
// find, 24 Dec: its chart is asked of the simulator on a thread, and a page first drawn at the shot was drawn without the
// answer: "NO GEARS YET", or the gears of the build before a script's edit).
//
//   tee-car-picture HEADLESS SIM OUT
//
// Three runs of flat-plane-v8-45: as shipped; its final drive 5.5 from the launch; and set to 5.5 by a script at the moment of the
// shot. The gearing chart of the last is the second's, point for point, and not the first's; and each has its lines.
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace
{
    struct Picture
    {
        int w = 0, h = 0, channels = 0;
        std::vector<unsigned char> rows;   // each a filter byte (0) and its pixels
        const unsigned char* at(int x, int y) const { return rows.data() + static_cast<std::size_t>(y) * static_cast<std::size_t>(1 + w * channels) + 1 + x * channels; }
    };

    std::uint32_t big(const unsigned char* p) { return static_cast<std::uint32_t>(p[0]) << 24 | static_cast<std::uint32_t>(p[1]) << 16 | static_cast<std::uint32_t>(p[2]) << 8 | p[3]; }

    // shell/files/Png.h's own files: 8 bits a channel, no filter, stored blocks
    bool read(const std::string& file, Picture& out)
    {
        std::ifstream in(file, std::ios::binary);
        const std::vector<unsigned char> b{ std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>() };
        std::vector<unsigned char> z;
        for (std::size_t at = 8; at + 12 <= b.size();)
        {
            const std::size_t n = big(&b[at]);
            const std::string kind(b.begin() + static_cast<std::ptrdiff_t>(at) + 4, b.begin() + static_cast<std::ptrdiff_t>(at) + 8);
            if (at + 12 + n > b.size())
                return false;
            if (kind == "IHDR")
            {
                out.w = static_cast<int>(big(&b[at + 8]));
                out.h = static_cast<int>(big(&b[at + 12]));
                out.channels = b[at + 17] == 6 ? 4 : b[at + 17] == 2 ? 3 : 0;
            }
            else if (kind == "IDAT")
                z.insert(z.end(), b.begin() + static_cast<std::ptrdiff_t>(at) + 8, b.begin() + static_cast<std::ptrdiff_t>(at + 8 + n));
            at += 12 + n;
        }
        for (std::size_t at = 2; at + 5 <= z.size();)
        {
            const bool last = (z[at] & 1) != 0, stored = (z[at] & 6) == 0;
            const std::size_t n = z[at + 1] | static_cast<std::size_t>(z[at + 2]) << 8;
            if (!stored || at + 5 + n > z.size())
                return false;
            out.rows.insert(out.rows.end(), z.begin() + static_cast<std::ptrdiff_t>(at) + 5, z.begin() + static_cast<std::ptrdiff_t>(at + 5 + n));
            at += 5 + n;
            if (last)
                break;
        }
        return out.w > 0 && out.channels > 0 && out.rows.size() == static_cast<std::size_t>(out.h) * static_cast<std::size_t>(1 + out.w * out.channels);
    }
}

int main(int argc, char** argv)
{
    if (argc != 4)
        return 2;
    const std::filesystem::path out = argv[3];
    std::filesystem::create_directories(out);
    const auto file = [&](const char* name) { return (out / name).generic_string(); };
    {
        std::ofstream script(file("car-edit.txt"));
        script << "0.05 set car.finalDrive 5.5\n0.05 shot " << file("car-edited.png") << "\n";
    }
    const std::string call = "\"" + std::string(argv[1]) + "\" --sim \"" + argv[2] + "\" --preset archetypes/flat-plane-v8-45 --workspace car --size 1440x900 ";
    const std::array<std::pair<const char*, std::string>, 3> runs{ { { "car-shipped.png", "--frames 5 --shot \"" + file("car-shipped.png") + "\"" },
                                                                     { "car-launched.png", "--frames 5 --set car.finalDrive=5.5 --shot \"" + file("car-launched.png") + "\"" },
                                                                     { "car-edited.png", "--script \"" + file("car-edit.txt") + "\"" } } };
    std::array<Picture, 3> pictures;
    for (std::size_t i = 0; i < runs.size(); ++i)
    {
        std::filesystem::remove(file(runs[i].first));
#if defined(_WIN32)
        const std::string line = "\"" + call + runs[i].second + "\"";   // (cmd takes the outer quotes away)
#else
        const std::string line = call + runs[i].second;
#endif
        if (std::system(line.c_str()) != 0 || !read(file(runs[i].first), pictures[i]) || pictures[i].w != 1440)
        {
            std::printf("FAILED: no picture %s\n", runs[i].first);
            return 1;
        }
    }
    // The gearing card's inside (1440 x 900: CarWorkspace::layout), without its frame.
    constexpr int x0 = 552, x1 = 1062, y0 = 432, y1 = 804;
    std::array<int, 3> ink{};
    int edited = 0, shipped = 0;
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x)
        {
            const auto differs = [&](std::size_t a, std::size_t b) {
                const unsigned char *p = pictures[a].at(x, y), *q = pictures[b].at(x, y);
                return p[0] != q[0] || p[1] != q[1] || p[2] != q[2];
            };
            edited += differs(1, 2) ? 1 : 0;
            shipped += differs(0, 1) ? 1 : 0;
            for (std::size_t i = 0; i < 3; ++i)
                if (const unsigned char* p = pictures[i].at(x, y); p[0] > 150 && p[1] > 150 && p[2] > 150)
                    ++ink[i];
        }
    std::printf("the chart's ink %d, %d, %d; the edited one's differs from the launched one's at %d points, the shipped one's at %d\n", ink[0], ink[1], ink[2], edited, shipped);
    bool ok = edited == 0 && shipped > 500;
    for (const int n : ink)
        ok = ok && n > 800;   // (seven lines and their words are some 1,300; a card that says there are no gears, some 100)
    std::printf(ok ? "ok\n" : "FAILED: a picture of CAR is not of the build as it was\n");
    return ok ? 0 : 1;
}
