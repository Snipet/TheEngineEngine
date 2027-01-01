// tests/shell/WheelProbeTest.cpp: the input probe's wheel part (input/g29/WheelProbe.h; docs/handoffs/b-g29-probe.md)
// over a stand-in HID port: no device is opened, nothing is sent anywhere. Its bounds, each a case:
//   PLAIN     without --switch no output report is written at all, to a G29 in compatibility mode or any other device
//   WORD      with it, nothing is sent unless the word is typed: no terminal, end of input, no answer in time, another
//             word: nothing sent, said, refused (the run ends with 3); typed: the two reports once each
//   NOTICE    what will be sent, to which device, what will happen to the wheel, the caution (hands clear), its undo
//             and the question: all in the print AND the window, before the word is asked for and before any write
//   OTHERS    never to another device: a G920, a G27, a gamepad, a C294 whose version is not a G29's; nothing to a
//             G29 at PS4 or already in its own mode; with two wheels only the G29 in compatibility mode, and a G29
//             already in its own mode not taken for the one that came back; two in compatibility mode: nothing
//   AGAIN     a second run after the switch took sends nothing; after it did not take, the two once more
//   SLOW      a wheel back at 8 s or 25 s (away meanwhile) is read as switched, with a line every 5 s while waited
//             for; back at 31 s, past the 30 s wait: not back, and to leave it plugged in and run again without the flag
//   FAILED    the first write failing: nothing more is sent, said, refused (VER-S: the second followed); the second's
//             reporting a failure: nothing more sent, the wheel waited for and looked at all the same (it may have
//             switched: the report makes it leave), one of three ends said: in its own mode, as it was, not back
//   NO ANSWER on a terminal (a pseudo-terminal), the real asker given no answer: the program ENDS, with 3 (VER-S: it
//             stayed until Enter, exit() waiting for the read) (POSIX)
//   SIGNAL    Ctrl-C while the word is awaited ends the program at once, nothing written (VER-S's find: SDL's own
//             handler only noted it); a child process, the real probeInput over the stand-in (POSIX)
//   READ      the raw input reports, each that differs printed; which bytes moved
//   LENGTH    the output report length from a report descriptor (the notice's padded length)
//   OWNER     the flag is the owner's to type: nothing in the tree's code passes it to the application (no test, no
//             script, no CI entry), the probe's own code and these cases apart
// The stand-in fails the case on any write it was not told to allow, and keeps every call made of it: without the
// flag the probe only lists, opens, reads and closes.
#ifndef _WIN32
// (glibc's <fcntl.h> declares the Linux call tee(2), whose name is our namespace's: renamed while it is read)
#define tee tee_syscall_renamed
#include <fcntl.h>
#undef tee
#endif
#include "input/g29/G29.h"
#include "input/g29/WheelProbe.h"
#include "InputProbe.h"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <deque>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#ifndef _WIN32
#include <csignal>
#include <cstdlib>
#include <poll.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace tee::input::g29;

namespace
{
    constexpr int kG920 = 0xC262, kG27 = 0xC29B, kF310 = 0xC21D;
    constexpr int kG29Version = 0x1350;

    struct Written
    {
        std::string path;
        std::vector<std::uint8_t> bytes;
    };

    // A HID port with made-up devices. A G29 in compatibility mode that is sent the switch's second report at
    // `takesLength` bytes leaves and comes back as 0xC24F a second later (0: no length takes), at the same path.
    class FakePort final : public HidPort
    {
    public:
        std::vector<HidDevice> devices;
        std::vector<Written> written;
        std::deque<std::vector<std::uint8_t>> reports;   // the open device's input reports, read in turn
        std::vector<std::string> events;                 // "print" / "write" in order, for the PRINT case
        std::set<std::string> calls;                     // every kind of call made of the port
        bool allowWrites = false;                        // a write not allowed: the case is red
        int failWrite = -1;                              // this write (0: the first) returns -1
        bool vanishes = false;                           // the switch's second report: the wheel leaves, never back
        int backAfterMs = 1000;                          // a switch taken: back in its own mode this long after
        bool awayWhileSwitching = false;                 // and not listed at all until then
        int length = 17;                                 // what outputReportLength() says (M3: Windows gives 17)
        std::size_t takesLength = 0;
        int nowMs = 0, backAtMs = -1;
        std::string openPath;

        std::vector<HidDevice> list() override
        {
            calls.insert("list");
            if (backAtMs >= 0 && nowMs >= backAtMs)
            {
                for (HidDevice& d : devices)
                    if (d.product == kCompat)
                        d.product = kG29;   // (the same path: the hardest case for "stop at the first that took")
                backAtMs = -1;
            }
            if (backAtMs >= 0 && awayWhileSwitching)
            {
                // the wheel away from the computer until it comes back (Windows setting it up): not listed meanwhile
                std::vector<HidDevice> here;
                for (const HidDevice& d : devices)
                    if (d.product != kCompat)
                        here.push_back(d);
                return here;
            }
            return devices;
        }
        bool open(const std::string& path) override
        {
            calls.insert("open");
            for (const HidDevice& d : devices)
                if (d.path == path)
                {
                    openPath = path;
                    return true;
                }
            return false;
        }
        int write(const std::uint8_t* b, std::size_t n) override
        {
            calls.insert("write");
            if (!allowWrites)
                FAIL("a write the case did not allow: " << hexBytes(b, n) << " to " << openPath);
            written.push_back({ openPath, std::vector<std::uint8_t>(b, b + n) });
            events.push_back("write");
            // the switch is taken (or the wheel leaves) before the write reports: it may report a failure BECAUSE it
            // worked (VER-S, 31 Dec)
            if (n > 2 && b[1] == 0xf8 && b[2] == 0x09 && n == takesLength)
                backAtMs = nowMs + backAfterMs;
            if (n > 2 && b[1] == 0xf8 && b[2] == 0x09 && vanishes)
                devices.clear();
            if (static_cast<int>(written.size()) - 1 == failWrite)
                return -1;
            return static_cast<int>(n);
        }
        int read(std::uint8_t* b, std::size_t n) override
        {
            calls.insert("read");
            if (reports.empty())
                return 0;
            const std::vector<std::uint8_t> r = reports.front();
            reports.pop_front();
            std::copy(r.begin(), r.begin() + static_cast<std::ptrdiff_t>(std::min(n, r.size())), b);
            return static_cast<int>(r.size());
        }
        int outputReportLength() override
        {
            calls.insert("length");
            return length;
        }
        void close() override
        {
            calls.insert("close");
            openPath.clear();
        }
        std::string error() override { return "stand-in"; }
        void sleep(int ms) override { nowMs += ms; }
    };

    HidDevice dev(int product, int version, const std::string& path, const std::string& name = "a wheel")
    {
        HidDevice d;
        d.vendor = kVendor;
        d.product = product;
        d.version = version;
        d.path = path;
        d.name = name;
        return d;
    }

    struct Run
    {
        FakePort port;
        std::vector<std::string> lines, window;
        std::string all;
        ConfirmAnswer answer{ ConfirmAnswer::How::typed, kConfirmWord };
        int asked = 0;
        std::size_t printsWhenAsked = 0, windowWhenAsked = 0;
        bool refused = false, took = false;

        void go(bool sendSwitch, bool writesAllowed = true)
        {
            port.allowWrites = sendSwitch && writesAllowed;
            WheelProbeOptions o;
            o.sendSwitch = sendSwitch;
            o.window = [&](const std::string& s) { window.push_back(s); };
            const std::size_t writtenBefore = port.written.size();   // (a second run's: the first one's writes)
            o.confirm = [&, writtenBefore](const char* word, int) {
                ++asked;
                printsWhenAsked = lines.size();
                windowWhenAsked = window.size();
                CHECK(std::string(word) == kConfirmWord);
                CHECK(port.written.size() == writtenBefore);   // asked before anything is written
                return answer;
            };
            WheelProbe p(port, o, [&](const std::string& s) {
                lines.push_back(s);
                port.events.push_back("print");
                all += s + "\n";
            });
            p.start();
            p.poll(0.5);
            p.finish();
            refused = p.refused();
            took = p.tookSwitch();
        }
        bool has(const std::string& s) const { return all.find(s) != std::string::npos; }
    };

    const std::vector<std::uint8_t> kFormA1{ 0x00, 0xf8, 0x0a, 0x00, 0x00, 0x00, 0x00, 0x00 };
    const std::vector<std::uint8_t> kFormA2{ 0x00, 0xf8, 0x09, 0x05, 0x01, 0x01, 0x00, 0x00 };
}

TEST_CASE("wheel probe: without --switch no output report is written, to any device", "[wheel][probe]")
{
    Run r;
    r.port.devices = { dev(kCompat, kG29Version, "p-compat"), dev(kG920, 0x0100, "p-g920"), dev(kF310, 0x0100, "p-pad") };
    r.port.takesLength = 8;
    r.go(false);
    CHECK(r.port.written.empty());
    CHECK(r.has("nothing is sent to any device"));
    CHECK(r.has("output reports written: 0"));
    CHECK(r.asked == 0);
    CHECK_FALSE(r.refused);
    // nothing but a list, an open, reads and a close: no write, not even the length asked
    CHECK(r.port.calls == std::set<std::string>{ "list", "open", "read", "close" });
    // and it reads the G29 there, in compatibility mode as it is
    CHECK(r.has("reading \"a wheel\" (vendor 0x046d, product 0xc294"));
}

TEST_CASE("wheel probe: --switch with the word typed sends the two reports once and says the wheel came back",
          "[wheel][probe]")
{
    Run r;
    r.port.devices = { dev(kCompat, kG29Version, "p-compat", "Driving Force EX") };
    r.port.takesLength = 8;
    r.go(true);
    CHECK(r.asked == 1);
    REQUIRE(r.port.written.size() == 2);
    CHECK(r.port.written[0].bytes == kFormA1);
    CHECK(r.port.written[1].bytes == kFormA2);
    CHECK(r.port.written[0].path == "p-compat");
    CHECK(r.took);
    CHECK_FALSE(r.refused);
    CHECK(r.has("wheel: wrote 00 f8 0a 00 00 00 00 00: returned 8"));
    CHECK(r.has("wheel: wrote 00 f8 09 05 01 01 00 00: returned 8"));
    CHECK(r.has("it took: the wheel came back in its own mode, as \"Driving Force EX\" (vendor 0x046d, product 0xc24f"));
    CHECK(r.has("the Logitech HID devices after: 1\n  \"Driving Force EX\" (vendor 0x046d, product 0xc24f"));
    CHECK(r.has("output reports written: 2, the switch took"));
    // not taking: the two once, and said
    Run n;
    n.port.devices = { dev(kCompat, 0x8900, "p-compat") };   // the G29's other version (lg4ff_g29_ident_info2)
    n.port.takesLength = 0;
    n.go(true);
    CHECK(n.port.written.size() == 2);
    CHECK_FALSE(n.took);
    CHECK(n.has("it did not take: the wheel is there as it was, in compatibility mode (no 0xC24F within 30 s)"));
}

TEST_CASE("wheel probe: --switch sends nothing without the word: no terminal, end of input, no answer, another word",
          "[wheel][probe]")
{
    const ConfirmAnswer answers[] = {
        { ConfirmAnswer::How::notTerminal, {} },  { ConfirmAnswer::How::endOfInput, {} },
        { ConfirmAnswer::How::timedOut, {} },     { ConfirmAnswer::How::typed, "switch" },
        { ConfirmAnswer::How::typed, "yes" },     { ConfirmAnswer::How::typed, "" },
        { ConfirmAnswer::How::typed, "SWITCH!" },
    };
    const char* said[] = { "there is no terminal to ask on", "the input ended before a word was typed",
                           "no word was typed in time",       "another word was typed",
                           "another word was typed",          "another word was typed",
                           "another word was typed" };
    for (std::size_t k = 0; k < std::size(answers); ++k)
    {
        Run r;
        r.port.devices = { dev(kCompat, kG29Version, "p-compat") };
        r.port.takesLength = 8;
        r.answer = answers[k];
        r.go(true, false);   // any write: red
        INFO("answer " << k << ": '" << answers[k].text << "'");
        CHECK(r.asked == 1);
        CHECK(r.port.written.empty());
        CHECK(r.refused);
        CHECK(r.has(std::string("wheel: NOTHING SENT: ") + said[k]));
        CHECK(std::any_of(r.window.begin(), r.window.end(), [&](const std::string& w) {
            return w.rfind(std::string("wheel: NOTHING SENT: ") + said[k], 0) == 0 &&
                   w.find("The wheel is as it was.") != std::string::npos;
        }));
    }
    // no asker at all (null): as no terminal
    FakePort port;
    port.devices = { dev(kCompat, kG29Version, "p-compat") };
    WheelProbeOptions o;
    o.sendSwitch = true;
    WheelProbe p(port, o, [](const std::string&) {});
    p.start();
    p.finish();
    CHECK(port.written.empty());   // (allowWrites false: a write was red already)
    CHECK(p.refused());
}

TEST_CASE("wheel probe: the notice, in the print and the window, comes before the word is asked and before any write",
          "[wheel][probe]")
{
    Run r;
    r.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    r.port.takesLength = 8;
    r.go(true);
    REQUIRE(r.asked == 1);
    std::string before;
    for (std::size_t i = 0; i < r.printsWhenAsked; ++i)
        before += r.lines[i] + "\n";
    std::string shown;
    for (std::size_t i = 0; i < r.windowWhenAsked; ++i)
        shown += r.window[i] + "\n";
    INFO(before);
    for (const std::string& words :
         { std::string("WHAT WILL BE SENT, AND TO WHICH DEVICE"),
           std::string("to: \"a wheel\" (vendor 0x046d, product 0xc294, version 0x1350, path p-compat), a G29 in "
                       "compatibility mode"),
           std::string("00 f8 0a 00 00 00 00 00"), std::string("00 f8 09 05 01 01 00 00"),
           std::string("Windows' HID API pads each with zeros to 17 bytes"),
           std::string("Nothing else is sent, and nothing to any other device"),
           std::string("what will happen to the wheel: it disconnects from the computer for a moment and connects "
                       "again as another device"),
           std::string("CAUTION: a G29 may turn by itself from stop to stop"),
           std::string("Keep your hands, and anything loose, clear of the wheel"),
           std::string("not something seen here: nobody here has one"),
           std::string("how to undo it: unplug the wheel's USB cable and plug it in again"),
           std::string("it has not been seen on Windows, nor on a real wheel by anyone here"),
           std::string("To send them, type SWITCH and press Enter. Anything else, or nothing within 60 s, sends "
                       "nothing.") })
    {
        CHECK(before.find(words) != std::string::npos);
        CHECK(shown.find(words) != std::string::npos);
    }
    // the print's first write comes after every line of the notice
    const auto firstWrite = std::find(r.port.events.begin(), r.port.events.end(), "write");
    REQUIRE(firstWrite != r.port.events.end());
    CHECK(static_cast<std::size_t>(std::count(r.port.events.begin(), firstWrite, "print")) >= r.printsWhenAsked);
}

TEST_CASE("wheel probe: --switch never writes to a G920, a G27, a gamepad or a C294 that is not a G29", "[wheel][probe]")
{
    Run r;
    r.port.devices = { dev(kG920, 0x0100, "p-g920", "G920"), dev(kG27, 0x1230, "p-g27", "G27"),
                       dev(kF310, 0x0100, "p-pad", "F310 gamepad"), dev(kCompat, 0x1230, "p-g27-compat", "a G27 at compat") };
    r.port.takesLength = 8;
    r.go(true, false);   // any write: red
    CHECK(r.port.written.empty());
    CHECK(r.asked == 0);
    CHECK(r.has("no G29 in compatibility mode (0xC294 with a G29's version): nothing sent"));
    CHECK(r.has("no G29 to read"));
    CHECK(r.has("\"a G27 at compat\" (vendor 0x046d, product 0xc294, version 0x1230, path p-g27-compat): not a G29"));
}

TEST_CASE("wheel probe: --switch sends nothing to a G29 at PS4 or in its own mode", "[wheel][probe]")
{
    for (const int product : { kG29Ps4, kG29 })
    {
        Run r;
        r.port.devices = { dev(product, kG29Version, "p-wheel") };
        r.port.takesLength = 8;
        r.go(true, false);   // any write: red
        CHECK(r.port.written.empty());
        CHECK(r.asked == 0);
        CHECK(r.has("nothing sent"));
        CHECK(r.has("reading \"a wheel\""));   // still read
    }
}

TEST_CASE("wheel probe: --switch with two wheels at once writes only to the G29 in compatibility mode, and to none of two",
          "[wheel][probe]")
{
    // a G29 in compatibility mode beside a G29 already in its own mode and a G920: the first alone is written to
    Run r;
    r.port.devices = { dev(kG29, kG29Version, "p-native", "a G29 native"), dev(kG920, 0x0100, "p-g920", "G920"),
                       dev(kCompat, kG29Version, "p-compat", "a G29 compat") };
    r.port.takesLength = 8;
    r.go(true);
    REQUIRE(r.port.written.size() == 2);
    for (const Written& w : r.port.written)
        CHECK(w.path == "p-compat");
    CHECK(r.has("it took: the wheel came back in its own mode, as \"a G29 compat\""));
    // the G29 already in its own mode is not taken for the one that came back (VER-S's LOW): none takes here
    Run n;
    n.port.devices = { dev(kG29, kG29Version, "p-native", "a G29 native"), dev(kCompat, kG29Version, "p-compat") };
    n.port.takesLength = 0;
    n.go(true);
    CHECK(n.port.written.size() == 2);
    CHECK_FALSE(n.took);
    CHECK(n.has("it did not take"));
    // two G29s in compatibility mode: which is meant is not known; nothing is sent to either, and not asked
    Run two;
    two.port.devices = { dev(kCompat, kG29Version, "p-one"), dev(kCompat, 0x8900, "p-two") };
    two.port.takesLength = 8;
    two.go(true, false);   // any write: red
    CHECK(two.port.written.empty());
    CHECK(two.asked == 0);
    CHECK(two.refused);
    CHECK(two.has("2 G29s in compatibility mode: NOTHING SENT"));
}

TEST_CASE("wheel probe: after a failed write nothing more is sent, and it is said", "[wheel][probe]")
{
    // the first fails: the second is never written, nothing is waited for, and the run is refused
    Run r;
    r.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    r.port.takesLength = 8;
    r.port.failWrite = 0;
    r.go(true);
    REQUIRE(r.port.written.size() == 1);
    CHECK(r.port.written[0].bytes == kFormA1);
    CHECK_FALSE(r.took);
    CHECK(r.refused);
    CHECK(r.has("wheel: the write of 00 f8 0a 00 00 00 00 00 FAILED: stand-in. NOTHING MORE SENT: the wheel should be as it "
                "was."));
    CHECK_FALSE(r.has("it took"));
    CHECK_FALSE(r.has("did not take"));
    CHECK(r.port.nowMs == 0);   // no wait for it to come back
}

TEST_CASE("wheel probe: the second report's write reporting a failure: nothing more sent, the wheel waited for and looked at",
          "[wheel][probe]")
{
    // it worked all the same (the wheel left as it switched, and came back in its own mode): said, and read
    Run took;
    took.port.devices = { dev(kCompat, kG29Version, "p-compat", "the wheel") };
    took.port.takesLength = 8;
    took.port.failWrite = 1;
    took.go(true);
    CHECK(took.port.written.size() == 2);
    CHECK(took.has("wheel: the write of 00 f8 09 05 01 01 00 00 reported a failure: stand-in. Nothing more is sent; the "
                   "wheel may have switched all the same: waiting to see"));
    CHECK(took.took);
    CHECK(took.has("it took: the wheel came back in its own mode, as \"the wheel\" (vendor 0x046d, product 0xc24f"));
    CHECK(took.has("(though the write reported a failure)"));
    CHECK(took.has("reading \"the wheel\""));
    CHECK_FALSE(took.refused);
    // it did not: the wheel there as it was
    Run asWas;
    asWas.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    asWas.port.takesLength = 0;
    asWas.port.failWrite = 1;
    asWas.go(true);
    CHECK(asWas.port.written.size() == 2);
    CHECK(asWas.port.nowMs > 0);   // waited for
    CHECK(asWas.has("it did not take: the wheel is there as it was, in compatibility mode"));
    // the wheel left and never came back, in either mode: said, with what to do
    Run gone;
    gone.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    gone.port.vanishes = true;
    gone.port.failWrite = 1;
    gone.go(true);
    CHECK(gone.port.written.size() == 2);
    CHECK(gone.has("the wheel did not come back within 30 s, in either mode. Leave it plugged in and run the probe again "
                   "without --switch: it may have switched late. To undo the switch after that: unplug it and plug it in "
                   "again"));
    CHECK(gone.has("no G29 to read"));
    // after a good second write, the same three ends (here: gone)
    Run goneOk;
    goneOk.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    goneOk.port.vanishes = true;
    goneOk.go(true);
    CHECK(goneOk.has("the wheel did not come back within 30 s, in either mode"));
}

TEST_CASE("wheel probe: with two G29s, the one read after the switch is the one that came back", "[wheel][probe]")
{
    // a G29 already in its own mode listed first, then the one in compatibility mode, which comes back at its own path
    Run r;
    r.port.devices = { dev(kG29, kG29Version, "p-native", "a G29 native"), dev(kCompat, kG29Version, "p-compat", "the one") };
    r.port.takesLength = 8;
    r.go(true);
    REQUIRE(r.took);
    CHECK(r.has("reading \"the one\""));
    CHECK_FALSE(r.has("reading \"a G29 native\""));
}

TEST_CASE("wheel probe: a wheel slow to come back is waited for 30 s, with a line every 5, and read as switched",
          "[wheel][probe]")
{
    // away from the computer while Windows sets it up, back in its own mode at 8 s and at 25 s: switched, both
    for (const int back : { 8000, 25000 })
    {
        Run r;
        r.port.devices = { dev(kCompat, kG29Version, "p-compat", "the wheel") };
        r.port.takesLength = 8;
        r.port.backAfterMs = back;
        r.port.awayWhileSwitching = true;
        r.go(true);
        INFO("back at " << back << " ms");
        CHECK(r.took);
        CHECK(r.has("it took: the wheel came back in its own mode"));
        CHECK(r.has("wheel: waiting for the wheel to come back: 5 of 30 s (the two reports were sent; Ctrl-C ends the probe "
                    "here, nothing more is sent)"));
        CHECK(r.has("waiting for the wheel to come back: 20 of 30 s") == (back > 20000));
        CHECK_FALSE(r.has("did not come back"));
    }
    // back at 31 s: past the wait: not back, with what to do (leave it plugged in, run again without the flag)
    Run late;
    late.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    late.port.takesLength = 8;
    late.port.backAfterMs = 31000;
    late.port.awayWhileSwitching = true;
    late.go(true);
    CHECK_FALSE(late.took);
    CHECK(late.has("waiting for the wheel to come back: 25 of 30 s"));
    CHECK(late.has("the wheel did not come back within 30 s, in either mode. Leave it plugged in and run the probe again "
                   "without --switch: it may have switched late."));
}

TEST_CASE("wheel probe: a second run after the switch took sends nothing; after it did not take, the two once more",
          "[wheel][probe]")
{
    Run r;
    r.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    r.port.takesLength = 8;
    r.go(true);
    REQUIRE(r.port.written.size() == 2);
    // the wheel is in its own mode now: a second run of the same port, --switch again, writes nothing, asks nothing
    r.asked = 0;
    r.go(true, false);   // any write: red
    CHECK(r.port.written.size() == 2);
    CHECK(r.asked == 0);
    CHECK(r.has("no G29 in compatibility mode"));
    // it did not take: the owner's second --switch, the word typed again, sends the two once more (once a run)
    Run n;
    n.port.devices = { dev(kCompat, kG29Version, "p-compat") };
    n.port.takesLength = 0;
    n.go(true);
    REQUIRE(n.port.written.size() == 2);
    n.go(true);
    CHECK(n.port.written.size() == 4);
}

#ifndef _WIN32
TEST_CASE("wheel probe: Ctrl-C while the word is awaited ends the probe at once, nothing written", "[wheel][probe]")
{
    // A child runs the application's own probeInput (SDL started as the probe starts it) over a stand-in G29 in
    // compatibility mode whose writes go down a pipe; its asker says it is waiting, then blocks. The parent sends
    // SIGINT: the child must die of it, and nothing must have come down the pipe.
    int written[2], ready[2], never[2];
    REQUIRE(pipe(written) == 0);
    REQUIRE(pipe(ready) == 0);
    REQUIRE(pipe(never) == 0);
    const pid_t child = fork();
    REQUIRE(child >= 0);
    if (child == 0)
    {
        std::signal(SIGINT, SIG_DFL);   // as a program starts (Catch's own handler is the parent's)
        struct PipePort final : HidPort
        {
            int fd;
            explicit PipePort(int f) : fd(f) {}
            std::vector<HidDevice> list() override { return { dev(kCompat, kG29Version, "p-compat") }; }
            bool open(const std::string&) override { return true; }
            int write(const std::uint8_t* b, std::size_t n) override
            {
                return static_cast<int>(::write(fd, b, n));
            }
            int read(std::uint8_t*, std::size_t) override { return 0; }
            int outputReportLength() override { return 17; }
            void close() override {}
            std::string error() override { return "stand-in"; }
            void sleep(int ms) override { usleep(static_cast<useconds_t>(ms) * 1000); }
        } port(written[1]);
        tee::app::ProbeHooks hooks;
        hooks.port = &port;
        hooks.window = [](const std::string&) {};
        hooks.confirm = [&](const char*, int) {
            const char c = 'A';
            (void) ::write(ready[1], &c, 1);
            char x;
            (void) ::read(never[0], &x, 1);   // blocks: the parent never writes
            return ConfirmAnswer{ ConfirmAnswer::How::typed, kConfirmWord };
        };
        const int code = tee::app::probeInput(1.0, true, true, &hooks);
        _exit(code == 0 ? 10 : 11);   // it should never get here
    }
    ::close(written[1]);
    ::close(ready[1]);
    // the child waiting for the word (its SDL started), at most 60 s
    pollfd pr{ ready[0], POLLIN, 0 };
    REQUIRE(poll(&pr, 1, 60000) == 1);
    char c = 0;
    REQUIRE(::read(ready[0], &c, 1) == 1);
    REQUIRE(kill(child, SIGINT) == 0);
    int status = 0;
    pid_t done = 0;
    for (int i = 0; i < 100 && done == 0; ++i)   // 5 s at most
    {
        done = waitpid(child, &status, WNOHANG);
        if (done == 0)
            usleep(50000);
    }
    if (done == 0)
    {
        kill(child, SIGKILL);
        waitpid(child, &status, 0);
    }
    INFO("the child " << (done == 0 ? "did not end on Ctrl-C (killed after 5 s)" : "ended"));
    CHECK(done == child);
    CHECK(WIFSIGNALED(status));
    CHECK((WIFSIGNALED(status) && WTERMSIG(status) == SIGINT));
    // nothing written
    pollfd pw{ written[0], POLLIN, 0 };
    std::uint8_t b[64];
    const ssize_t got = poll(&pw, 1, 0) == 1 ? ::read(written[0], b, sizeof b) : 0;
    CHECK(got == 0);
    ::close(written[0]);
    ::close(ready[0]);
    ::close(never[0]);
    ::close(never[1]);
}

TEST_CASE("wheel probe: with no answer on a terminal the program ends, with 3, nothing written", "[wheel][probe]")
{
    // A child's stdin and stderr are a pseudo-terminal (as the owner's console), its stdout /dev/null; it runs the
    // application's own probeInput with the console's own asker, given 1 s, over a stand-in G29 in compatibility mode
    // whose writes go down a pipe, and ends as main does (exit). Nothing is typed: it must end by itself, with 3.
    const int master = posix_openpt(O_RDWR | O_NOCTTY);
    REQUIRE(master >= 0);
    REQUIRE(grantpt(master) == 0);
    REQUIRE(unlockpt(master) == 0);
    const char* name = ptsname(master);
    REQUIRE(name != nullptr);
    const std::string slaveName = name;
    int written[2];
    REQUIRE(pipe(written) == 0);
    const pid_t child = fork();
    REQUIRE(child >= 0);
    if (child == 0)
    {
        std::signal(SIGINT, SIG_DFL);
        const int slave = ::open(slaveName.c_str(), O_RDWR);
        const int null = ::open("/dev/null", O_WRONLY);
        if (slave < 0 || null < 0)
            _exit(20);
        dup2(slave, 0);
        dup2(slave, 2);
        dup2(null, 1);
        struct PipePort final : HidPort
        {
            int fd;
            explicit PipePort(int f) : fd(f) {}
            std::vector<HidDevice> list() override { return { dev(kCompat, kG29Version, "p-compat") }; }
            bool open(const std::string&) override { return true; }
            int write(const std::uint8_t* b, std::size_t n) override { return static_cast<int>(::write(fd, b, n)); }
            int read(std::uint8_t*, std::size_t) override { return 0; }
            int outputReportLength() override { return 17; }
            void close() override {}
            std::string error() override { return "stand-in"; }
            void sleep(int ms) override { usleep(static_cast<useconds_t>(ms) * 1000); }
        } port(written[1]);
        tee::app::ProbeHooks hooks;
        hooks.port = &port;
        hooks.confirm = [](const char* word, int) { return tee::app::askOnConsole(word, 1); };
        std::exit(tee::app::probeInput(0.2, true, true, &hooks));   // as main returns
    }
    ::close(written[1]);
    // drain what the child shows on its terminal; wait 30 s at most for it to end
    int status = 0;
    pid_t done = 0;
    char buf[4096];
    for (int i = 0; i < 600 && done == 0; ++i)
    {
        pollfd pm{ master, POLLIN, 0 };
        while (poll(&pm, 1, 0) == 1 && (pm.revents & POLLIN) != 0 && ::read(master, buf, sizeof buf) > 0)
            ;
        done = waitpid(child, &status, WNOHANG);
        if (done == 0)
            usleep(50000);
    }
    if (done == 0)
    {
        kill(child, SIGKILL);
        waitpid(child, &status, 0);
    }
    INFO("the child " << (done == 0 ? "did not end with no answer (killed after 30 s)" : "ended"));
    CHECK(done == child);
    CHECK(WIFEXITED(status));
    CHECK((WIFEXITED(status) && WEXITSTATUS(status) == 3));
    pollfd pw{ written[0], POLLIN, 0 };
    std::uint8_t b[64];
    const ssize_t got = poll(&pw, 1, 0) == 1 ? ::read(written[0], b, sizeof b) : 0;
    CHECK(got == 0);
    ::close(written[0]);
    ::close(master);
}
#endif

TEST_CASE("wheel probe: the flag is the owner's: nothing in the tree's code passes it but the probe's own", "[wheel][probe]")
{
    namespace fs = std::filesystem;
    const fs::path root = TEE_SOURCE_DIR;
    // the probe's own code (the option, its help, the probe's words) and these cases; and tee-wheel-dump's own flag of
    // the same name (app/WheelDump.cpp: a macOS developer's tool, built only by name, never installed or run by a test)
    const std::set<std::string> own = { "app/Options.cpp", "app/Options.h", "app/InputProbe.cpp", "app/InputProbe.h",
                                        "shell/input/g29/WheelProbe.cpp", "shell/input/g29/WheelProbe.h",
                                        "tests/shell/WheelProbeTest.cpp", "app/WheelDump.cpp" };
    const std::set<std::string> kinds = { ".cpp", ".h", ".hpp", ".c", ".mm", ".m", ".txt", ".cmake", ".sh", ".ps1",
                                          ".bat", ".py", ".yml", ".yaml", ".json", ".fm", ".in" };
    const std::string flag = std::string("--") + "switch";   // (this file's own search, split so it does not find itself)
    std::vector<std::string> found;
    int read = 0;
    for (const char* top : { "app", "shell", "tests", "scripts", "cmake", ".github", "host", "ui", "sim", "tools" })
    {
        if (!fs::exists(root / top))
            continue;
        for (auto it = fs::recursive_directory_iterator(root / top); it != fs::recursive_directory_iterator(); ++it)
        {
            if (!it->is_regular_file() || kinds.count(it->path().extension().string()) == 0)
                continue;
            const std::string rel = fs::relative(it->path(), root).generic_string();
            if (own.count(rel) != 0)
                continue;
            std::ifstream f(it->path(), std::ios::binary);
            std::stringstream text;
            text << f.rdbuf();
            ++read;
            if (text.str().find(flag) != std::string::npos)
                found.push_back(rel);
        }
    }
    for (const char* file : { "CMakeLists.txt", "CMakePresets.json" })
    {
        std::ifstream f(root / file, std::ios::binary);
        std::stringstream text;
        text << f.rdbuf();
        if (text.str().find(flag) != std::string::npos)
            found.push_back(file);
    }
    INFO("files read: " << read);
    REQUIRE(read > 100);   // the search reached the tree
    for (const std::string& f : found)
        UNSCOPED_INFO("passes the flag: " << f);
    CHECK(found.empty());
}

TEST_CASE("wheel probe: the raw reports read, each that differs printed, and which bytes moved", "[wheel][probe]")
{
    Run r;
    r.port.devices = { dev(kG29Ps4, kG29Version, "p-ps4") };
    r.port.reports = { { 0x01, 0x80, 0xff }, { 0x01, 0x80, 0xff }, { 0x01, 0x80, 0x10 }, { 0x01, 0x82, 0x10 } };
    r.go(false);
    CHECK(r.port.written.empty());
    CHECK(r.has("report 01 80 ff\n"));
    CHECK(r.has("report 01 80 10\n"));
    CHECK(r.has("report 01 82 10\n"));
    CHECK(std::count(r.lines.begin(), r.lines.end(), std::string("     0.50 s: report 01 80 ff")) == 1);   // not twice
    CHECK(r.has("4 input reports read"));
    CHECK(r.has("bytes that moved: byte 1 (80 to 82), byte 2 (10 to ff)"));
}

TEST_CASE("wheel probe: the output report length from a report descriptor", "[wheel][probe]")
{
    // no report id; an output of 16 bytes (size 8, count 16): 17 with the id's byte, as Windows gives it
    const std::uint8_t a[] = { 0x05, 0x01, 0x09, 0x04, 0xA1, 0x01, 0x75, 0x08, 0x95, 0x10, 0x91, 0x02, 0xC0 };
    CHECK(outputReportLengthOf(a, sizeof a) == 17);
    // two outputs under one id: 7 bytes and 4 bits, rounded up: 8, and the id's byte
    const std::uint8_t b[] = { 0x85, 0x03, 0x75, 0x08, 0x95, 0x07, 0x91, 0x02, 0x75, 0x01, 0x95, 0x04, 0x91, 0x02 };
    CHECK(outputReportLengthOf(b, sizeof b) == 9);
    // inputs only: none
    const std::uint8_t c[] = { 0x75, 0x08, 0x95, 0x10, 0x81, 0x02 };
    CHECK(outputReportLengthOf(c, sizeof c) == 0);
    // cut short: none
    const std::uint8_t d[] = { 0x75 };
    CHECK(outputReportLengthOf(d, sizeof d) == 0);
    // the two reports, 8 bytes each, the report id 0 first
    REQUIRE(switchReports().size() == 2);
    CHECK(switchReports()[0] == kFormA1);
    CHECK(switchReports()[1] == kFormA2);
}
