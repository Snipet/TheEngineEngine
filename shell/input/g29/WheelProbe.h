// shell/input/g29/WheelProbe.h: the input probe's wheel part (TheEngineEngine --probe-input --probe-wheel [--switch];
// docs/handoffs/b-g29-probe.md), the logic alone over a HidPort, so that a case drives it with a stand-in device.
//
// Two roads to a G29 on Windows with no outside software (docs/handoffs/m3-wheel.md):
//   road 2, always: the G29 found (any of its modes) opened through the HID API and only READ: every input report
//     that differs from the one before printed byte for byte, then which bytes moved. Nothing is written.
//   road 1, only with --switch: a G29 in compatibility mode (kindOf: Kind::compat, 046D:C294 with a G29's version)
//     sent kToNative, the two reports the macOS reader sends at every plug-in (hid-lg4ff's switch to the wheel's own
//     mode), each once, 8 bytes (the report id 0 first; Windows' HID API pads each to the device's own output report
//     length itself, hidapi's hid_write). First a notice, in the print and in the window: what will be sent, to which
//     device, what will happen to the wheel (a caution: it may turn by itself), how it is undone; then a word asked
//     for (kConfirmWord, then Enter), typed on the terminal. Nothing is sent on a timer: no terminal, end of input,
//     another word, or none within the time: nothing sent, said (refused()). Only one G29 in compatibility mode: two
//     at once, nothing sent. The device is listed again just before the write. No other report is ever written, to
//     any device: none without --switch, none to another wheel (a G920, a G27), a gamepad, or a G29 at PS4 or
//     already in its own mode.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace tee::input::g29
{
    // A HID device as the HID API lists it.
    struct HidDevice
    {
        int vendor = 0, product = 0, version = 0;   // version: bcdDevice (the HID API's release number)
        std::string path, name;
    };

    // The HID API, as the probe uses it (app/InputProbe.cpp: SDL's SDL_hid_*). One device open at a time.
    class HidPort
    {
    public:
        virtual ~HidPort() = default;
        virtual std::vector<HidDevice> list() = 0;                       // every Logitech HID device now
        virtual bool open(const std::string& path) = 0;
        virtual int write(const std::uint8_t* bytes, std::size_t n) = 0; // bytes written, or -1
        virtual int read(std::uint8_t* bytes, std::size_t n) = 0;        // without waiting: bytes, 0 none, -1 error
        virtual int outputReportLength() = 0;                            // the open device's, report id included; 0 unknown
        virtual void close() = 0;
        virtual std::string error() = 0;                                 // the last call's failure, in the API's words
        virtual void sleep(int milliseconds) = 0;                        // (a case's stand-in moves its own clock)
    };

    // The word the owner types (then Enter) for road 1's two reports to be sent.
    inline constexpr const char* kConfirmWord = "SWITCH";

    // What came of asking for the word.
    struct ConfirmAnswer
    {
        enum class How : std::uint8_t
        {
            typed,         // a line was typed: `text`
            notTerminal,   // the input, or the window the question is shown in, is not a terminal: nobody to ask
            endOfInput,
            timedOut,
        };
        How how = How::notTerminal;
        std::string text;
    };

    struct WheelProbeOptions
    {
        bool sendSwitch = false;   // --switch: road 1
        // How long the wheel is waited for, to come back in its own mode: 30 s (VER-S, 1 Jan: Windows' first set-up of
        // the wheel in its own mode may take longer than 5 s, and a wheel told "did not come back" would be unplugged
        // and the switch undone); a line every 5 s while it waits, so that it is not taken for hung
        int comeBackMs = 30000;
        int waitLineMs = 5000;
        int answerSeconds = 60;    // how long the word is waited for (said in the notice; the asker keeps it)
        // Asks for the word on the terminal (null: there is none). The application's reads a line from the console.
        std::function<ConfirmAnswer(const char* word, int seconds)> confirm;
        // Where the notice and its question are shown besides the print (null: the print alone): the application's
        // window (stderr), so that a print sent to a file still lets the owner read what they are asked.
        std::function<void(const std::string&)> window;
    };

    // The two output reports of road 1, 8 bytes each, the report id 0 first.
    std::vector<std::vector<std::uint8_t>> switchReports();
    // The output report length, report id included, as Windows gives it (HIDP_CAPS::OutputReportByteLength): from the
    // device's report descriptor, the largest of its output reports (each report id's Output items: report size times
    // count, in bits, rounded up to bytes) plus the report id's byte. 0 when it has no output report or does not parse.
    int outputReportLengthOf(const std::uint8_t* descriptor, std::size_t n);
    // "f8 0a 00 ...": bytes as the print shows them.
    std::string hexBytes(const std::uint8_t* bytes, std::size_t n);

    class WheelProbe
    {
    public:
        WheelProbe(HidPort& port, WheelProbeOptions options, std::function<void(const std::string&)> print);
        ~WheelProbe();
        // The Logitech devices listed; with --switch, road 1; then the G29 there (any mode) opened to be read.
        void start();
        // Every input report waiting, each that differs from the one before printed; `seconds` since the listening
        // began, for the print.
        void poll(double seconds);
        // Which bytes moved, from the first report read to the last; the reports written, if any.
        void finish();

        int reportsWritten() const noexcept { return written_; }
        bool tookSwitch() const noexcept { return took_; }
        // --switch asked and nothing sent because the word was not given, or not to one G29 alone, or a write failed
        // (nothing more sent after it): the run fails
        bool refused() const noexcept { return refused_; }
        bool reading() const noexcept { return reading_; }

    private:
        void identity(const char* when);
        void say(const std::string& line);   // the print and the window
        bool roadOne(const HidDevice& wheel);
        bool cameBack(const std::vector<std::string>& nativeBefore, HidDevice& now);

        HidPort& port_;
        WheelProbeOptions options_;
        std::function<void(const std::string&)> print_;
        int written_ = 0, reports_ = 0;
        bool took_ = false, refused_ = false, reading_ = false;
        std::vector<std::uint8_t> last_, low_, high_;
        std::string cameBackPath_;
    };
}
