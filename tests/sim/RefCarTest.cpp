// tests/sim/RefCarTest.cpp: sim/ref stays the owner's original byte for byte, and the one stated departure of the null
// test's reference (tests/sim/ref-car-speed.patch) is kept with its reason (card D, 24 Dec).
//   - every file of sim/ref is the one its SEED.tsv names, by its sha256;
//   - the record: the original's car steps its speed as a float every sample, and coasting at 250 km/h it moves in a
//     fixed amount whatever the force: an EXPECTED difference, the departure's reason, not a failure to mend here (the
//     reference is never edited: docs/plan/01-rules.md rule 1); the copy with the stated mend coasts as its drag and
//     rolling say, which is what the null now compares the simulator's car with.
#include "support/Ref.h"

#include <catch2/catch_test_macros.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace
{
    // SHA-256 (FIPS 180-4), for SEED.tsv's sums
    std::string sha256(const std::string& data)
    {
        static const std::uint32_t k[64] = {
            0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98,
            0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
            0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8,
            0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
            0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819,
            0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
            0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7,
            0xc67178f2};
        std::uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        std::string m = data;
        const std::uint64_t bits = std::uint64_t(data.size()) * 8;
        m += char(0x80);
        while (m.size() % 64 != 56)
            m += char(0);
        for (int i = 7; i >= 0; --i)
            m += char((bits >> (8 * i)) & 0xff);
        auto rotr = [](std::uint32_t x, int n) { return (x >> n) | (x << (32 - n)); };
        for (std::size_t off = 0; off < m.size(); off += 64)
        {
            std::uint32_t w[64];
            for (int i = 0; i < 16; ++i)
                w[i] = (std::uint32_t(std::uint8_t(m[off + 4 * i])) << 24) | (std::uint32_t(std::uint8_t(m[off + 4 * i + 1])) << 16) |
                       (std::uint32_t(std::uint8_t(m[off + 4 * i + 2])) << 8) | std::uint32_t(std::uint8_t(m[off + 4 * i + 3]));
            for (int i = 16; i < 64; ++i)
            {
                const std::uint32_t s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ (w[i - 15] >> 3);
                const std::uint32_t s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ (w[i - 2] >> 10);
                w[i] = w[i - 16] + s0 + w[i - 7] + s1;
            }
            std::uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
            for (int i = 0; i < 64; ++i)
            {
                const std::uint32_t t1 = hh + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
                const std::uint32_t t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
                hh = g;
                g = f;
                f = e;
                e = d + t1;
                d = c;
                c = b;
                b = a;
                a = t1 + t2;
            }
            h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
        }
        char out[65];
        for (int i = 0; i < 8; ++i)
            std::snprintf(out + 8 * i, 9, "%08x", h[i]);
        return std::string(out, 64);
    }

    std::string readFile(const std::filesystem::path& p)
    {
        std::ifstream f(p, std::ios::binary);
        std::ostringstream s;
        s << f.rdbuf();
        return s.str();
    }

    // The speed after `seconds` of coasting from v0 by m_eff dv/dt = -(0.6 cdA v |v| + roll), as RoadSpeedTest's
    double coasted(double v0, double seconds, double mass, double jW, double r, double cdA, double roll)
    {
        const double m = mass + jW / (r * r);
        auto a = [&](double v) { return -(0.6 * cdA * v * std::fabs(v) + (v > 0.0 ? roll : 0.0)) / m; };
        double v = v0;
        const double h = 1.0e-3;
        for (double t = 0.0; t < seconds - 0.5 * h; t += h)
        {
            const double k1 = a(v), k2 = a(v + 0.5 * h * k1), k3 = a(v + 0.5 * h * k2), k4 = a(v + h * k3);
            v += h / 6.0 * (k1 + 2.0 * k2 + 2.0 * k3 + k4);
        }
        return v;
    }

    struct Coast
    {
        double lost = 0.0;      // what the car lost, m/s
        double want = 0.0;      // what its drag and rolling say
    };

    // The reference in DRIVE (the car, of `kg`), started and idling in neutral; then the car put at `kmh` (its speed and its
    // wheels') and left to coast `seconds` with the pedals off
    Coast coastLoss(tee::RefPlayer& p, double kmh, double seconds, double kg)
    {
        p.reset();
        p.setDefaults();
        REQUIRE(p.setDial("drive", 1.0));
        REQUIRE(p.setDial("mass", kg));
        p.input() = {};
        p.input().gear = 0;
        p.start(60.0f, 1.0f);
        std::vector<float> l(512), r(512);
        const int per = int(p.sampleRate() / 512.0 + 0.5);
        for (int i = 0; i < 2 * per; ++i)
            p.process(l.data(), r.data(), 512);
        std::string e;
        double radius = 0.0;
        REQUIRE(p.shared().read(p.sharedSchema(), "car.radius", radius, e));
        const double v0 = kmh / 3.6;
        INFO(e);
        REQUIRE(p.shared().write(p.sharedSchema(), "car.v", v0, e));
        REQUIRE(p.shared().write(p.sharedSchema(), "car.wW", v0 / radius, e));
        for (int i = 0; i < int(seconds * per); ++i)
            p.process(l.data(), r.data(), 512);
        double v = 0.0, mass = 0.0, jW = 0.0, cdA = 0.0, roll = 0.0;
        REQUIRE(p.shared().read(p.sharedSchema(), "car.v", v, e));
        REQUIRE(p.shared().read(p.sharedSchema(), "car.mass", mass, e));
        REQUIRE(p.shared().read(p.sharedSchema(), "car.jW", jW, e));
        REQUIRE(p.shared().read(p.sharedSchema(), "car.cdA", cdA, e));
        REQUIRE(p.shared().read(p.sharedSchema(), "car.roll", roll, e));
        return {v - v0, coasted(v0, seconds, mass, jW, radius, cdA, roll) - v0};
    }
}

TEST_CASE("sim/ref is the original byte for byte: every file's sha256 is SEED.tsv's", "[ref][seed]")
{
    const std::filesystem::path dir = TEE_SOURCE_SIM_DIR;
    std::istringstream in(readFile(dir / "SEED.tsv"));
    std::string line;
    std::getline(in, line);   // (its header)
    std::set<std::string> named;
    while (std::getline(in, line))
    {
        if (line.empty())
            continue;
        const auto a = line.find('\t'), b = line.rfind('\t');
        REQUIRE(a != std::string::npos);
        const std::string file = line.substr(0, a), sum = line.substr(b + 1);
        named.insert(file);
        INFO(file);
        CHECK(sha256(readFile(dir / file)) == sum);
    }
    for (const auto& e : std::filesystem::directory_iterator(dir))
    {
        const std::string name = e.path().filename().string();
        INFO(name << ": in sim/ref and not in its SEED.tsv");
        CHECK((name == "SEED.tsv" || named.count(name) == 1));
    }
}

TEST_CASE("the record: the original's car coasting at 250 km/h sticks in the rounding; the stated mend's coasts as it should",
          "[ref][record]")
{
    const auto original = tee::test::refPlayer(48000.0);
    const auto mended = tee::test::refPlayerMended(48000.0);
    // (at the v8's 4,048 kg, the car FP measured)
    const Coast before = coastLoss(*original, 250.0, 4.0, 4048.0), after = coastLoss(*mended, 250.0, 4.0, 4048.0);
    std::printf("record: coasting from 250 km/h for 4 s: the original's car %+.4f m/s (its forces say %+.4f), with the "
                "stated mend %+.4f (%+.4f)\n", before.lost, before.want, after.lost, after.want);
    INFO("the original " << before.lost << " m/s against " << before.want << "; the mended copy " << after.lost << " against " << after.want);
    // the EXPECTED difference, the departure's reason: the original's loss is its float's fixed amount, not its forces'
    CHECK(std::fabs(before.lost - before.want) > 0.05 * std::fabs(before.want));
    // and the stated mend coasts as its forces say
    CHECK(std::fabs(after.lost - after.want) < 0.02 * std::fabs(after.want));
}
