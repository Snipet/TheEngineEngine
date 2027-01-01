// shell/input/g29/WheelProbe.cpp: WheelProbe.h.
#include "WheelProbe.h"

#include "G29.h"

#include <algorithm>
#include <cstdio>

namespace tee::input::g29
{
    namespace
    {
        std::string format(const char* f, int a = 0, int b = 0, int c = 0)
        {
            char s[256];
            std::snprintf(s, sizeof s, f, a, b, c);
            return s;
        }

        std::string who(const HidDevice& d)
        {
            return "\"" + d.name + "\" (vendor " + format("0x%04x, product 0x%04x, version 0x%04x", d.vendor, d.product,
                                                         d.version) +
                   ", path " + d.path + ")";
        }

        const char* kindWords(const HidDevice& d)
        {
            switch (kindOf(d.vendor, d.product, d.version))
            {
                case Kind::g29: return "a G29 in its own mode (0xC24F)";
                case Kind::compat: return "a G29 in compatibility mode (0xC294: its switch at PS3)";
                case Kind::ps4: return "a G29 with its switch at PS4 (0xC260)";
                default: return "not a G29: left alone";
            }
        }

        // The first G29 listed of `kind`; any G29 when `any`.
        bool find(const std::vector<HidDevice>& ds, Kind kind, bool any, HidDevice& out)
        {
            for (const HidDevice& d : ds)
            {
                const Kind k = kindOf(d.vendor, d.product, d.version);
                if ((any && k != Kind::none) || (!any && k == kind))
                {
                    out = d;
                    return true;
                }
            }
            return false;
        }
    }

    std::vector<std::vector<std::uint8_t>> switchReports()
    {
        std::vector<std::vector<std::uint8_t>> out;
        for (const Report& r : kToNative)
        {
            std::vector<std::uint8_t> bytes(8, 0);   // byte 0: the report id, 0
            std::copy(r.begin(), r.end(), bytes.begin() + 1);
            out.push_back(bytes);
        }
        return out;
    }

    int outputReportLengthOf(const std::uint8_t* d, std::size_t n)
    {
        // short items (HID 1.11, 6.2.2.2): a prefix byte (tag 4 bits, type 2, size 2: 0, 1, 2 or 4 bytes), then data;
        // a long item (0xFE) is skipped by its own length
        std::uint32_t size = 0, count = 0, id = 0;
        std::vector<std::pair<std::uint32_t, std::uint64_t>> bits;   // report id -> its Output items' bits
        std::vector<std::pair<std::uint32_t, std::uint32_t>> stack;  // Push and Pop (size, count)
        std::size_t i = 0;
        while (i < n)
        {
            const std::uint8_t prefix = d[i];
            if (prefix == 0xFE)
            {
                if (i + 2 >= n)
                    return 0;
                i += 3u + d[i + 1];
                continue;
            }
            const std::size_t len = (prefix & 3) == 3 ? 4 : (prefix & 3);
            if (i + 1 + len > n)
                return 0;
            std::uint32_t v = 0;
            for (std::size_t b = 0; b < len; ++b)
                v |= static_cast<std::uint32_t>(d[i + 1 + b]) << (8 * b);
            switch (prefix & 0xFC)
            {
                case 0x74: size = v; break;    // Report Size
                case 0x94: count = v; break;   // Report Count
                case 0x84: id = v; break;      // Report ID
                case 0xA4: stack.emplace_back(size, count); break;   // Push
                case 0xB4:                                            // Pop
                    if (!stack.empty())
                    {
                        size = stack.back().first;
                        count = stack.back().second;
                        stack.pop_back();
                    }
                    break;
                case 0x90:                     // Output
                {
                    auto it = std::find_if(bits.begin(), bits.end(), [&](const auto& x) { return x.first == id; });
                    if (it == bits.end())
                    {
                        bits.emplace_back(id, 0);
                        it = bits.end() - 1;
                    }
                    it->second += static_cast<std::uint64_t>(size) * count;
                    break;
                }
                default: break;
            }
            i += 1 + len;
        }
        std::uint64_t most = 0;
        for (const auto& [rid, b] : bits)
            most = std::max(most, (b + 7) / 8);
        return most == 0 ? 0 : static_cast<int>(most + 1);   // the report id's byte (0 when the device has none)
    }

    std::string hexBytes(const std::uint8_t* bytes, std::size_t n)
    {
        std::string s;
        for (std::size_t i = 0; i < n; ++i)
            s += format(i == 0 ? "%02x" : " %02x", bytes[i]);
        return s;
    }

    WheelProbe::WheelProbe(HidPort& port, WheelProbeOptions options, std::function<void(const std::string&)> print)
        : port_(port), options_(options), print_(std::move(print))
    {
    }

    WheelProbe::~WheelProbe()
    {
        if (reading_)
            port_.close();
    }

    void WheelProbe::identity(const char* when)
    {
        const std::vector<HidDevice> ds = port_.list();
        print_(std::string("wheel: the Logitech HID devices ") + when + ": " + (ds.empty() ? "none" : std::to_string(ds.size())));
        for (const HidDevice& d : ds)
            print_("  " + who(d) + ": " + kindWords(d));
    }

    void WheelProbe::say(const std::string& line)
    {
        print_(line);
        if (options_.window)
            options_.window(line);
    }

    bool WheelProbe::cameBack(const std::vector<std::string>& nativeBefore, HidDevice& now)
    {
        // a G29 in its own mode that was not one before (a second G29 already in its own mode is not it)
        for (int waited = 0; waited <= options_.comeBackMs; waited += 250)
        {
            if (waited > 0 && options_.waitLineMs > 0 && waited % options_.waitLineMs == 0 && waited < options_.comeBackMs)
                say(format("wheel: waiting for the wheel to come back: %d of %d s (the two reports were sent; Ctrl-C ends "
                           "the probe here, nothing more is sent)",
                           waited / 1000, options_.comeBackMs / 1000));
            for (const HidDevice& d : port_.list())
                if (kindOf(d.vendor, d.product, d.version) == Kind::g29 &&
                    std::find(nativeBefore.begin(), nativeBefore.end(), d.path) == nativeBefore.end())
                {
                    now = d;
                    return true;
                }
            port_.sleep(250);
        }
        return false;
    }

    bool WheelProbe::roadOne(const HidDevice& wheel)
    {
        // the device's output report length, for the notice (Windows pads each report to it): opened only to ask it
        int length = 0;
        if (port_.open(wheel.path))
        {
            length = port_.outputReportLength();
            port_.close();
        }
        const std::vector<std::vector<std::uint8_t>> reports = switchReports();
        say("");
        say("wheel: --switch: WHAT WILL BE SENT, AND TO WHICH DEVICE");
        say("  to: " + who(wheel) + ", a G29 in compatibility mode (its switch at PS3)");
        say("  two reports, each once, 8 bytes, the report id 0 first:");
        for (const auto& r : reports)
            say("    " + hexBytes(r.data(), r.size()));
        if (length > 8)
            say(format("  (Windows' HID API pads each with zeros to %d bytes, the device's output report length)", length));
        say("  they are the two commands macOS sends this wheel at every plug-in (from Linux's hid-lg4ff driver). "
            "Nothing else is sent, and nothing to any other device.");
        say("  what will happen to the wheel: it disconnects from the computer for a moment and connects again as "
            "another device, the G29's own mode (0xC24F), the one macOS and Linux use, in which its clutch and "
            "shifter are reported. Windows sets that device up by itself, as for any new USB device. A game that "
            "expects the wheel as it is now sees the other mode until the wheel is unplugged.");
        say("  CAUTION: a G29 may turn by itself from stop to stop when it connects, and so may do it when it comes "
            "back in its own mode. Keep your hands, and anything loose, clear of the wheel. (This is from what is "
            "known of the G29, not something seen here: nobody here has one.)");
        say("  how to undo it: unplug the wheel's USB cable and plug it in again (or move its switch from PS3 to "
            "PS4 and back). It then starts as it does now, as from the box. That is what the first report asks the "
            "wheel to do, and how this wheel has behaved on macOS, which sends these two reports at every plug-in; "
            "it has not been seen on Windows, nor on a real wheel by anyone here.");
        say(std::string("  To send them, type ") + kConfirmWord +
            format(" and press Enter. Anything else, or nothing within %d s, sends nothing.", options_.answerSeconds));

        const ConfirmAnswer a = options_.confirm ? options_.confirm(kConfirmWord, options_.answerSeconds) : ConfirmAnswer{};
        const char* why = nullptr;
        switch (a.how)
        {
            case ConfirmAnswer::How::notTerminal: why = "there is no terminal to ask on (the input, or the window, is not one)"; break;
            case ConfirmAnswer::How::endOfInput: why = "the input ended before a word was typed"; break;
            case ConfirmAnswer::How::timedOut: why = "no word was typed in time"; break;
            case ConfirmAnswer::How::typed:
                if (a.text != kConfirmWord)
                    why = "another word was typed";
                break;
        }
        if (why != nullptr)
        {
            refused_ = true;
            say(std::string("wheel: NOTHING SENT: ") + why + ". The wheel is as it was.");
            return false;
        }
        // the same device, and still the one G29 in compatibility mode, or nothing is sent
        std::vector<std::string> nativeBefore;
        int compat = 0;
        bool still = false;
        for (const HidDevice& d : port_.list())
        {
            const Kind k = kindOf(d.vendor, d.product, d.version);
            if (k == Kind::g29)
                nativeBefore.push_back(d.path);
            if (k == Kind::compat)
            {
                ++compat;
                still = still || d.path == wheel.path;
            }
        }
        if (!still || compat != 1)
        {
            refused_ = true;
            say("wheel: NOTHING SENT: the G29 in compatibility mode is gone, or is not the only one now");
            return false;
        }
        if (!port_.open(wheel.path))
        {
            say("wheel: NOTHING SENT: the device did not open: " + port_.error());
            return false;
        }
        bool secondFailed = false;
        for (std::size_t i = 0; i < reports.size(); ++i)
        {
            const auto& r = reports[i];
            const int n = port_.write(r.data(), r.size());
            ++written_;
            if (n > 0)
            {
                say("wheel: wrote " + hexBytes(r.data(), r.size()) + ": returned " + std::to_string(n));
                continue;
            }
            const std::string e = n < 0 ? port_.error() : std::string("nothing was written");
            if (i == 0)
            {
                // the undo rests on the first report (revert upon a USB reset): after it failed nothing more is sent
                // (VER-S, 31 Dec: measured, the second followed a failed first)
                port_.close();
                refused_ = true;
                say("wheel: the write of " + hexBytes(r.data(), r.size()) + " FAILED: " + e +
                    ". NOTHING MORE SENT: the wheel should be as it was.");
                return false;
            }
            // the second report makes the wheel leave the computer: its write may report a failure BECAUSE it worked
            // (VER-S, 31 Dec): nothing more is sent, and the wheel is waited for and looked at as after a good write
            secondFailed = true;
            say("wheel: the write of " + hexBytes(r.data(), r.size()) + " reported a failure: " + e +
                ". Nothing more is sent; the wheel may have switched all the same: waiting to see");
        }
        port_.close();
        HidDevice now;
        if (cameBack(nativeBefore, now))
        {
            took_ = true;
            cameBackPath_ = now.path;   // road 2 reads this one (VER-S's LOW: not the first G29 listed)
            say("wheel: it took: the wheel came back in its own mode, as " + who(now) +
                (secondFailed ? " (though the write reported a failure)" : ""));
            return true;
        }
        // not in its own mode: as it was (a G29 in compatibility mode there again), or not back at all
        bool asItWas = false;
        for (const HidDevice& d : port_.list())
            asItWas = asItWas || kindOf(d.vendor, d.product, d.version) == Kind::compat;
        if (asItWas)
            say(format("wheel: it did not take: the wheel is there as it was, in compatibility mode (no 0xC24F within %d s)",
                       options_.comeBackMs / 1000));
        else
            say(format("wheel: the wheel did not come back within %d s, in either mode. Leave it plugged in and run the "
                       "probe again without --switch: it may have switched late. To undo the switch after that: unplug "
                       "it and plug it in again (it then starts as it does from the box)",
                       options_.comeBackMs / 1000));
        return false;
    }

    void WheelProbe::start()
    {
        identity("before");
        HidDevice wheel;
        if (options_.sendSwitch)
        {
            int compat = 0;
            for (const HidDevice& d : port_.list())
                compat += kindOf(d.vendor, d.product, d.version) == Kind::compat ? 1 : 0;
            if (compat > 1)
            {
                refused_ = true;
                say("wheel: --switch: " + std::to_string(compat) + " G29s in compatibility mode: NOTHING SENT (which "
                    "one is meant is not known: unplug all but one and run it again)");
            }
            else if (find(port_.list(), Kind::compat, false, wheel))
            {
                roadOne(wheel);
                identity("after");
            }
            else
                print_("wheel: --switch: no G29 in compatibility mode (0xC294 with a G29's version): nothing sent");
        }
        else
            print_("wheel: nothing is sent to any device (road 1's switch only with --switch)");
        // road 2: the G29 there, whichever mode, only read: the one that came back, when the switch took
        bool found = false;
        if (!cameBackPath_.empty())
            for (const HidDevice& d : port_.list())
                if (d.path == cameBackPath_)
                {
                    wheel = d;
                    found = true;
                }
        if (!found && !find(port_.list(), Kind::none, true, wheel))
        {
            print_("wheel: no G29 to read");
            return;
        }
        if (!port_.open(wheel.path))
        {
            print_("wheel: " + who(wheel) + " did not open to be read: " + port_.error());
            return;
        }
        reading_ = true;
        print_("wheel: reading " + who(wheel) + "'s input reports (nothing written): each that differs from the one "
               "before, byte for byte");
    }

    void WheelProbe::poll(double seconds)
    {
        if (!reading_)
            return;
        std::uint8_t buf[256];
        for (int i = 0; i < 64; ++i)
        {
            const int n = port_.read(buf, sizeof buf);
            if (n < 0)
            {
                print_(format("wheel: %d.%02d s: the read failed (unplugged?): ", static_cast<int>(seconds),
                              static_cast<int>(seconds * 100) % 100) +
                       port_.error());
                port_.close();
                reading_ = false;
                return;
            }
            if (n == 0)
                return;
            const std::vector<std::uint8_t> r(buf, buf + n);
            ++reports_;
            if (low_.empty())
                low_ = high_ = r;
            for (std::size_t b = 0; b < r.size() && b < low_.size(); ++b)
            {
                low_[b] = std::min(low_[b], r[b]);
                high_[b] = std::max(high_[b], r[b]);
            }
            if (r != last_)
                print_(format("%6d.%02d s: report ", static_cast<int>(seconds), static_cast<int>(seconds * 100) % 100) +
                       hexBytes(r.data(), r.size()));
            last_ = r;
        }
    }

    void WheelProbe::finish()
    {
        if (reading_)
        {
            port_.close();
            reading_ = false;
        }
        print_("wheel: summary: " + std::to_string(reports_) + " input reports read");
        std::string moved;
        for (std::size_t b = 0; b < low_.size(); ++b)
            if (low_[b] != high_[b])
                moved += (moved.empty() ? "" : ", ") + format("byte %d (%02x to %02x)", static_cast<int>(b), low_[b], high_[b]);
        if (reports_ > 0)
            print_("  bytes that moved: " + (moved.empty() ? std::string("none") : moved));
        print_("  output reports written: " + std::to_string(written_) + (took_ ? ", the switch took" : ""));
    }
}
