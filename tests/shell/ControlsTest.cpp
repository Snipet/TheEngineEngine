// tests/shell/ControlsTest.cpp: the driver's rules (shell/input/Driver.h) and the Controls over a stand-in engine.
#include "input/Controls.h"
#include "input/Driver.h"
#include "input/Keys.h"
#include "player/TonePlayer.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <string>
#include <string_view>
#include <vector>

using namespace tee;
using namespace tee::input;
using Catch::Approx;

namespace
{
    // dt seconds on, in frames of a sixtieth
    const ControlsFrame& run(Driver& d, double seconds, const EngineSeen& seen = {})
    {
        const int frames = static_cast<int>(seconds * 60.0 + 0.5);
        for (int i = 0; i < frames; ++i)
            d.advance(1.0f / 60.0f, seen);
        return d.frame();
    }
}

TEST_CASE("shell: the default bindings are the ones docs/controls.md lists", "[shell][input]")
{
    const std::vector<Binding> b = defaultBindings();
    CHECK(actionOf(b, key::kUp) == Action::throttle);
    CHECK(actionOf(b, key::kW) == Action::throttle);
    CHECK(actionOf(b, key::kDown) == Action::brake);
    CHECK(actionOf(b, key::kS) == Action::brake);
    CHECK(actionOf(b, key::kLeftShift) == Action::clutch);
    CHECK(actionOf(b, key::kE) == Action::shiftUp);
    CHECK(actionOf(b, key::kPageUp) == Action::shiftUp);
    CHECK(actionOf(b, key::kQ) == Action::shiftDown);
    CHECK(actionOf(b, key::kPageDown) == Action::shiftDown);
    CHECK(actionOf(b, key::kN) == Action::neutral);
    CHECK(actionOf(b, key::kSpace) == Action::handbrake);
    CHECK(actionOf(b, key::kReturn) == Action::start);
    CHECK(actionOf(b, key::k1) == Action::gear1);
    CHECK(actionOf(b, key::k6) == Action::gear6);
    CHECK(actionOf(b, key::kA) == Action::none);
    // every bound key has a name, and the names read back
    for (const Binding& binding : b)
    {
        CHECK_FALSE(keyName(binding.key).empty());
        CHECK(keyFromName(keyName(binding.key)) == binding.key);
        CHECK(actionFromName(actionName(binding.action)) == binding.action);
    }
    CHECK(keyFromName("no such key") == 0);
}

TEST_CASE("shell: a pedal eases down while its key is held and back when it is let go", "[shell][input]")
{
    DriverSettings s;
    s.throttle = { 0.30f, 0.18f };
    Driver d(s);
    d.set(Source::keyboard, Action::throttle, true);
    CHECK(run(d, 0.15).throttle == Approx(0.5).margin(0.03));
    CHECK(run(d, 0.20).throttle == 1.0f);
    d.set(Source::keyboard, Action::throttle, true);        // a repeat changes nothing
    CHECK(run(d, 0.05).throttle == 1.0f);
    d.set(Source::keyboard, Action::throttle, false);
    CHECK(run(d, 0.09).throttle == Approx(0.5).margin(0.04));
    CHECK(run(d, 0.20).throttle == 0.0f);

    // a long frame does not slam it
    d.set(Source::keyboard, Action::brake, true);
    d.advance(5.0f, {});
    CHECK(d.frame().brake == 1.0f);
    d.set(Source::keyboard, Action::brake, false);
    d.advance(0.01f, {});
    CHECK(d.frame().brake < 1.0f);
    CHECK(d.frame().brake > 0.8f);
}

TEST_CASE("shell: two keys of one action, and two sources, each let go of their own", "[shell][input]")
{
    Driver d;
    d.set(Source::keyboard, Action::throttle, true);
    d.set(Source::gamepad, Action::throttle, true);
    run(d, 0.5);
    d.set(Source::keyboard, Action::throttle, false);
    CHECK(run(d, 0.5).throttle == 1.0f);                    // the gamepad still holds it
    d.release(Source::gamepad);
    CHECK(run(d, 0.5).throttle == 0.0f);
}

TEST_CASE("shell: a gamepad's triggers and the Panel's strip are analogue, and the largest wins", "[shell][input]")
{
    Driver d;
    d.setAnalog(0.4f, 0.25f, -0.5f);
    CHECK(run(d, 0.02).throttle == Approx(0.4f));
    CHECK(d.frame().brake == Approx(0.25f));
    CHECK(d.frame().steer == Approx(-0.5f));
    d.setStrip(0.7f, true);
    CHECK(run(d, 0.02).throttle == Approx(0.7f));
    d.setStrip(0.7f, false);
    CHECK(run(d, 0.02).throttle == Approx(0.4f));
    d.setAnalog(7.0f, -3.0f, 9.0f);                         // out of range: held to it
    CHECK(run(d, 0.02).throttle == 1.0f);
    CHECK(d.frame().brake == 0.0f);
    CHECK(d.frame().steer == 1.0f);
}

TEST_CASE("shell: the start key says start while held, on when let go, and off after a second on a running engine",
          "[shell][input]")
{
    Driver d;
    EngineSeen running;
    running.running = true;
    CHECK(run(d, 0.1).ignition == 0);
    d.set(Source::keyboard, Action::start, true);
    CHECK(run(d, 0.3).ignition == 2);
    d.set(Source::keyboard, Action::start, false);
    // let go before the engine runs: the starter goes on cranking by itself until it does
    CHECK(run(d, 0.5).ignition == 2);
    CHECK(run(d, 0.1, running).ignition == 1);
    // and gives up after crankMax (2 s) on an engine that never catches: on, not cranking
    Driver dead;
    dead.set(Source::keyboard, Action::start, true);
    dead.set(Source::keyboard, Action::start, false);
    CHECK(run(dead, 1.5).ignition == 2);
    CHECK(run(dead, 0.6).ignition == 1);

    // a short press on a running engine changes nothing
    d.set(Source::keyboard, Action::start, true);
    CHECK(run(d, 0.3, running).ignition == 2);
    d.set(Source::keyboard, Action::start, false);
    CHECK(run(d, 0.1, running).ignition == 1);
    // held a second: it says start for as long as the key is down, then off
    d.set(Source::keyboard, Action::start, true);
    CHECK(run(d, 1.2, running).ignition == 2);
    d.set(Source::keyboard, Action::start, false);
    CHECK(run(d, 0.1, {}).ignition == 0);
    // held a second on an engine that was not running when the key went down: the starter, and then on
    d.set(Source::keyboard, Action::start, true);
    run(d, 1.5, {});
    d.set(Source::keyboard, Action::start, false);
    CHECK(run(d, 0.1, running).ignition == 1);
}

TEST_CASE("shell: the start key's hold is counted in real time: a stalled frame counts whole, a late release does not",
          "[shell][input]")
{
    // A host hands a turn's key events in before advance() (DesktopHost and FunkGui 0.29's App both handle the events,
    // then tick): the frame that sees a press is time before it, the frame that sees a release let it go inside it.
    EngineSeen running;
    running.running = true;
    const auto frames = [&](Driver& d, std::initializer_list<float> dts) {
        for (const float dt : dts)
            d.advance(dt, running);
        return d.frame().ignition;
    };

    // (i) a 1.4 s hold with a frame that stalled 0.82 s inside it (shell.window.edits, 17 Dec): it stops the engine
    // (with the pedals' clamp it counted 0.75 s and did not)
    Driver d;
    d.set(Source::keyboard, Action::start, true);
    CHECK(frames(d, { 0.1f, 0.1f, 0.1f, 0.82f, 0.1f, 0.1f }) == 2);
    d.set(Source::keyboard, Action::start, false);
    CHECK(frames(d, { 0.1f }) == 0);
    // and at 4 frames a second as at 60
    Driver slow;
    slow.set(Source::keyboard, Action::start, true);
    frames(slow, { 0.25f, 0.25f, 0.25f, 0.25f, 0.25f });
    slow.set(Source::keyboard, Action::start, false);
    CHECK(frames(slow, { 0.25f }) == 0);
    Driver fast;
    fast.set(Source::keyboard, Action::start, true);
    run(fast, 1.4, running);
    fast.set(Source::keyboard, Action::start, false);
    CHECK(run(fast, 0.1, running).ignition == 0);

    // (ii) a tap whose release is seen only after a 2 s stall: the stall is not held time (no more than the clamp)
    Driver tap;
    tap.set(Source::keyboard, Action::start, true);
    CHECK(frames(tap, { 0.1f }) == 2);
    tap.set(Source::keyboard, Action::start, false);
    CHECK(frames(tap, { 2.0f, 0.1f }) == 1);
    // nor is a stall before the press, seen in the press's own frame
    Driver late;
    late.set(Source::keyboard, Action::start, true);
    CHECK(frames(late, { 2.0f }) == 2);
    late.set(Source::keyboard, Action::start, false);
    CHECK(frames(late, { 0.1f, 0.1f, 0.1f }) == 1);  // (after startLeast's latch)

    // (iii) the pedals keep their clamp: a 2 s frame moves a pedal as a 0.25 s one does
    DriverSettings s;
    s.throttle = { 0.30f, 0.18f };
    Driver pedal(s);
    pedal.set(Source::keyboard, Action::throttle, true);
    CHECK(frames(pedal, { 2.0f }) == 0);
    CHECK(pedal.frame().throttle == Approx(0.25 / 0.30));
}

TEST_CASE("shell: a tap of the start key shorter than a frame still says start for a moment", "[shell][input]")
{
    // (on a running engine, where the starter does not crank on by itself: only startLeast)
    EngineSeen running;
    running.running = true;
    Driver d;
    d.set(Source::keyboard, Action::start, true);
    d.set(Source::keyboard, Action::start, false);          // down and up between two frames
    CHECK(d.advance(1.0f / 60.0f, running).ignition == 2);
    CHECK(run(d, 0.1, running).ignition == 2);              // for startLeast seconds
    CHECK(run(d, 0.1, running).ignition == 1);
    // and a slow frame (the window drawing at ten a second) sees it too
    d.set(Source::keyboard, Action::start, true);
    d.set(Source::keyboard, Action::start, false);
    CHECK(d.advance(0.1f, running).ignition == 2);
    CHECK(d.advance(0.1f, running).ignition == 2);
    CHECK(d.advance(0.1f, running).ignition == 2);
    CHECK(d.advance(0.1f, running).ignition == 1);
    // a late first frame (the window opening: a long dt, all of it before the press) does not use the tap up
    Driver late;
    late.set(Source::keyboard, Action::start, true);
    late.set(Source::keyboard, Action::start, false);
    CHECK(late.advance(1.2f, running).ignition == 2);
    CHECK(late.advance(1.0f / 60.0f, running).ignition == 2);
    CHECK(run(late, 0.1, running).ignition == 2);
    CHECK(run(late, 0.1, running).ignition == 1);
    // on a stopped engine a tap cranks it until it runs (found on DRIVE: the window's first focus event let the key
    // go a moment after it went down, and 0.15 s of starter did not start the simulator)
    Driver tap;
    tap.set(Source::keyboard, Action::start, true);
    tap.set(Source::keyboard, Action::start, false);
    CHECK(tap.advance(0.25f, {}).ignition == 2);
    CHECK(run(tap, 1.0).ignition == 2);
    CHECK(run(tap, 0.1, running).ignition == 1);
}

TEST_CASE("shell: the shift keys count presses, once a press", "[shell][input]")
{
    Driver d;
    d.set(Source::keyboard, Action::shiftUp, true);
    d.set(Source::keyboard, Action::shiftUp, true);         // the keyboard's repeat
    CHECK(run(d, 0.1).shiftUp == 1);
    d.set(Source::keyboard, Action::shiftUp, false);
    d.set(Source::keyboard, Action::shiftUp, true);
    d.set(Source::keyboard, Action::shiftDown, true);
    CHECK(run(d, 0.1).shiftUp == 2);
    CHECK(d.frame().shiftDown == 1);
}

TEST_CASE("shell: with the automatic clutch a gear key shifts until the gearbox is there", "[shell][input]")
{
    Driver d;
    REQUIRE(d.settings().autoClutch);
    EngineSeen seen;
    seen.running = true;
    seen.gearKnown = true;
    seen.gear = 0;
    d.set(Source::keyboard, Action::gear3, true);
    d.set(Source::keyboard, Action::gear3, false);
    // a gearbox that takes each press
    int last = 0;
    for (int i = 0; i < 240; ++i)
    {
        const ControlsFrame& f = d.advance(1.0f / 60.0f, seen);
        if (f.shiftUp != last)
        {
            last = f.shiftUp;
            ++seen.gear;
        }
        CHECK(f.lever == 0);                                // the lever stays in neutral: the gearbox's own clutch
    }
    CHECK(seen.gear == 3);
    CHECK(d.frame().shiftUp == 3);
    CHECK(d.frame().shiftDown == 0);

    // neutral from third: three presses down
    d.press(Action::neutral);
    int lastDown = 0;
    for (int i = 0; i < 240; ++i)
    {
        const ControlsFrame& f = d.advance(1.0f / 60.0f, seen);
        if (f.shiftDown != lastDown)
        {
            lastDown = f.shiftDown;
            --seen.gear;
        }
    }
    CHECK(seen.gear == 0);
    CHECK(d.frame().shiftDown == 3);

    // a gearbox that refuses: the key gives up after its tries
    d.requestGear(5);
    for (int i = 0; i < 1200; ++i)
        d.advance(1.0f / 60.0f, seen);
    CHECK(d.frame().shiftUp == 3 + d.settings().seekTries);
    // and with no gearbox to ask, a gear key does nothing
    const int before = d.frame().shiftUp;
    d.requestGear(2);
    run(d, 2.0, {});
    CHECK(d.frame().shiftUp == before);
}

TEST_CASE("shell: without the automatic clutch a gear key moves the lever", "[shell][input]")
{
    DriverSettings s;
    s.autoClutch = false;
    Driver d(s);
    d.set(Source::keyboard, Action::gear2, true);
    CHECK(run(d, 0.1).lever == 2);
    CHECK(d.frame().shiftUp == 0);
    d.press(Action::neutral);
    CHECK(run(d, 0.1).lever == 0);
    d.set(Source::keyboard, Action::clutch, true);
    CHECK(run(d, 0.5).clutch == 1.0f);
}

TEST_CASE("shell: the Controls drive a stand-in engine from keys and from a Panel's controls", "[shell][input]")
{
    player::TonePlayer tone;
    tone.prepare(48000.0, 256);
    Controls controls(tone, tone);
    const TelemetrySource& tel = tone;
    const int state = tel.findValue(telemetry::kState);
    const int speed = tel.findValue(telemetry::kSpeed);
    const int gear = tel.findValue(telemetry::kGear);
    REQUIRE(state >= 0);
    REQUIRE(speed >= 0);
    REQUIRE(gear >= 0);
    std::vector<float> l(800), r(800);
    const auto frames = [&](int n) {
        for (int i = 0; i < n; ++i)
        {
            controls.tick(1.0f / 60.0f);
            tone.process(l.data(), r.data(), 800);
        }
    };

    CHECK_FALSE(controls.key(key::kA, true));               // not bound: not taken
    CHECK(controls.key(key::kReturn, true));
    frames(12);
    CHECK(controls.key(key::kReturn, false));
    frames(60);
    CHECK(tel.value(state) == 2.0);
    const double idle = tel.value(speed);
    CHECK(idle > 50.0);                                     // rad/s

    // the Panel's strip is the throttle
    const AppServices services = controls.services();
    PanelControls p;
    p.throttle = 1.0f;
    services.panelControls(p);
    frames(60);
    CHECK(tel.value(speed) > 3.0 * idle);
    CHECK(services.controls().throttle == 1.0f);
    p.throttle = -1.0f;
    p.shiftUp = 2;                                          // two presses of its shift
    services.panelControls(p);
    frames(150);
    CHECK(tel.value(speed) < 1.5 * idle);
    CHECK(tel.value(gear) == 2.0);
    p.leverSet = true;                                      // its gear control: fourth
    p.lever = 4;
    services.panelControls(p);
    frames(120);
    CHECK(tel.value(gear) == 4.0);

    // a text field has the keyboard: no key drives
    controls.key(key::kW, true);
    controls.setTyping(true);
    frames(30);
    CHECK(controls.frame().throttle == 0.0f);
    CHECK_FALSE(controls.key(key::kW, true));
    controls.setTyping(false);

    // the Panel's start button, held a second: off
    p.startHeld = true;
    services.panelControls(p);
    frames(80);
    p.startHeld = false;
    services.panelControls(p);
    frames(60);
    CHECK(tel.value(state) == 0.0);
    CHECK(controls.frame().ignition == 0);

    controls.setStatus("a line");
    CHECK(services.status() == "a line");
}

TEST_CASE("shell: a Panel's clutch and handbrake bars, the frame's mode, the mouse's clutch", "[shell][input]")
{
    player::TonePlayer tone;
    tone.prepare(48000.0, 256);
    Controls controls(tone, tone);
    const AppServices services = controls.services();
    PanelControls p;
    p.clutch = 0.6f;
    p.handbrake = 1.0f;
    services.panelControls(p);
    controls.tick(1.0f / 60.0f);
    CHECK(controls.frame().clutch == Approx(0.6f));
    CHECK(controls.frame().handbrake == 1.0f);
    p.clutch = -1.0f;                   // let go: the pedals are the keys' again (nothing)
    p.handbrake = -1.0f;
    services.panelControls(p);
    controls.tick(1.0f / 60.0f);
    CHECK(controls.frame().clutch == 0.0f);
    CHECK(controls.frame().handbrake == 0.0f);

    // the frame's own clutch bar (FrameServices::clutch) and the mode
    controls.driver().setClutchStrip(0.3f, true);
    controls.driver().setMode(2);
    controls.tick(1.0f / 60.0f);
    CHECK(controls.frame().clutch == Approx(0.3f));
    CHECK(controls.frame().mode == 2);
    controls.driver().setClutchStrip(0.0f, false);
    controls.tick(1.0f / 60.0f);
    CHECK(controls.frame().clutch == 0.0f);
}

TEST_CASE("shell: the start key does nothing while the engine is not ready (its compile), and works after",
          "[shell][input]")
{
    Driver d;
    d.setStartEnabled(false);
    d.set(Source::keyboard, Action::start, true);
    CHECK(run(d, 0.3).ignition == 0);
    d.set(Source::keyboard, Action::start, false);
    CHECK(run(d, 2.5).ignition == 0);          // nothing latched to crank later
    d.setStartEnabled(true);
    CHECK(run(d, 0.1).ignition == 0);
    d.set(Source::keyboard, Action::start, true);
    d.set(Source::keyboard, Action::start, false);
    CHECK(run(d, 0.1).ignition == 2);
}

TEST_CASE("shell: a truck's switches latch: Z the splitter, X the range, J the engine brake (ctl.buttons)", "[shell][input]")
{
    Driver d;
    CHECK(run(d, 0.05).buttons == 0);
    d.set(Source::keyboard, Action::splitter, true);
    d.set(Source::keyboard, Action::splitter, false);
    CHECK(run(d, 0.05).buttons == kButtonSplitter);
    d.set(Source::keyboard, Action::engineBrake, true);
    CHECK(run(d, 0.5).buttons == (kButtonSplitter | kButtonEngineBrake));   // held: still one press
    d.set(Source::keyboard, Action::engineBrake, false);
    d.set(Source::keyboard, Action::range, true);
    d.set(Source::keyboard, Action::range, false);
    CHECK(run(d, 0.05).buttons == (kButtonSplitter | kButtonEngineBrake | kButtonRange));
    d.set(Source::keyboard, Action::splitter, true);                    // pressed again: off
    d.set(Source::keyboard, Action::splitter, false);
    CHECK(run(d, 0.05).buttons == (kButtonEngineBrake | kButtonRange));
    // the default keys
    CHECK(actionOf(defaultBindings(), key::kZ) == Action::splitter);
    CHECK(actionOf(defaultBindings(), key::kX) == Action::range);
    CHECK(actionOf(defaultBindings(), key::kJ) == Action::engineBrake);
    CHECK(actionFromName("enginebrake") == Action::engineBrake);
}

TEST_CASE("shell: an automatic's or a CVT's selector: R, N, D on the lever whatever the clutch; out of D only at a crawl",
          "[shell][input]")
{
    Driver d;                                                       // the automatic clutch on (the default)
    d.setGearbox(Gearbox::selector);
    EngineSeen still;                                               // at rest
    EngineSeen moving;
    moving.kmh = 40.0f;
    const auto step = [&](const EngineSeen& seen) { return d.advance(0.1f, seen).lever; };
    CHECK(step(still) == 0);                                        // N
    d.press(Action::shiftUp);
    CHECK(step(still) == 1);                                        // D, and held there frame after frame
    CHECK(step(still) == 1);
    d.press(Action::shiftUp);
    CHECK(step(still) == 1);                                        // (D is the top)
    // at speed a shift down does nothing (no neutral hoping for a kickdown); at a crawl D to N to R
    CHECK(step(moving) == 1);
    d.press(Action::shiftDown);
    CHECK(step(moving) == 1);
    CHECK(step(still) == 1);
    d.press(Action::shiftDown);
    CHECK(step(still) == 0);
    d.press(Action::shiftDown);
    CHECK(step(still) == -1);                                       // R (the box takes it only at a crawl)
    d.press(Action::shiftUp);
    CHECK(step(still) == 0);                                        // R to N
    // the keys: 1 to 6 D, N N at any speed, reverse R; no seek (no shift presses)
    const int ups = d.frame().shiftUp;
    d.press(Action::gear3);
    CHECK(step(moving) == 1);
    d.press(Action::neutral);
    CHECK(step(moving) == 0);                                       // N at speed: explicit
    d.press(Action::gear1);
    step(moving);
    d.press(Action::reverse);
    CHECK(step(still) == -1);
    for (int i = 0; i < 20; ++i)
        step(still);
    CHECK(d.frame().shiftUp == ups);                                // nothing seeks on a selector
    // another box: back to neutral and the presses' own rules (the lever 0 with the automatic clutch)
    d.setGearbox(Gearbox::shifts);
    d.press(Action::shiftUp);
    CHECK(step(still) == 0);
    CHECK(d.frame().shiftUp == ups + 1);
}

TEST_CASE("shell: the eighteen-speed: keys to the lever's positions, a shift the next of its eighteen, Z and X after it",
          "[shell][input]")
{
    Driver d;                                                       // the automatic clutch on: the lever passes
    d.setGearbox(Gearbox::eighteen);
    EngineSeen seen;
    const auto frame = [&] { return d.advance(0.1f, seen); };
    d.press(Action::gear3);
    CHECK(frame().lever == 3);
    d.press(Action::gear5);
    CHECK(frame().lever == 5);                                      // the L slot
    d.press(Action::gear6);
    CHECK(frame().lever == 5);                                      // 6: nothing
    d.press(Action::reverse);
    CHECK(frame().lever == -1);
    d.press(Action::neutral);
    CHECK(frame().lever == 0);
    // the shifts: from N the first gear (L, low range, low split), then each of the eighteen in order
    const auto gearOf = [&](const ControlsFrame& f) {
        const int r = (f.buttons & kButtonRange) != 0, s = (f.buttons & kButtonSplitter) != 0;
        if (f.lever == 5)
            return r == 0 ? 1 + s : 0;
        if (f.lever < 1 || f.lever > 4)
            return 0;
        return r == 0 ? 1 + 2 * f.lever + s : 9 + 2 * f.lever + s;
    };
    d.press(Action::shiftDown);
    CHECK(gearOf(frame()) == 0);                                    // nothing below neutral
    for (int g = 1; g <= 18; ++g)
    {
        d.press(Action::shiftUp);
        CHECK(gearOf(frame()) == g);
    }
    d.press(Action::shiftUp);
    CHECK(gearOf(frame()) == 18);                                   // refused at the top
    for (int g = 17; g >= 1; --g)
    {
        d.press(Action::shiftDown);
        CHECK(gearOf(frame()) == g);
    }
    d.press(Action::shiftDown);
    CHECK(gearOf(frame()) == 1);                                    // refused at the bottom
    // Z (the splitter) and X (the range) toggle from where the press left them: up to 12 (lever 1, high, split)
    for (int g = 2; g <= 12; ++g)
        d.press(Action::shiftUp);
    CHECK(gearOf(frame()) == 12);
    d.press(Action::splitter);
    CHECK(gearOf(frame()) == 11);
    d.press(Action::range);
    CHECK(gearOf(frame()) == 3);                                    // low range, low split, lever 1
    // nothing works the clutch: the pedal stays where the driver has it
    CHECK(frame().clutch == 0.0f);
    d.setGearbox(Gearbox::shifts);
    CHECK(frame().lever == 0);
}

TEST_CASE("shell: the automatic clutch switched: off, the lever passes and a gear key moves it; on again, the H-lever to neutral",
          "[shell][input]")
{
    Driver d;                                                       // on (the default): the lever 0, a gear key seeks
    d.requestGear(3);
    CHECK(run(d, 0.1).lever == 0);
    DriverSettings off = d.settings();
    off.autoClutch = false;
    d.setSettings(off);
    d.requestGear(3);
    CHECK(run(d, 0.1).lever == 3);                                  // the H-lever itself
    d.set(Source::keyboard, Action::clutch, true);
    CHECK(run(d, 0.5).clutch == 1.0f);                              // the clutch the driver's
    d.set(Source::keyboard, Action::clutch, false);
    DriverSettings on = d.settings();
    on.autoClutch = true;
    d.setSettings(on);
    CHECK(run(d, 0.1).lever == 0);                                  // back on: the lever to neutral
    // a wheel's pedals are seen while it is read, and not after it is let go
    CHECK_FALSE(d.wheelPedals());
    d.setWheel(0.0f, 0.0f, 0.0f);
    CHECK(d.wheelPedals());
    d.release(Source::wheel);
    CHECK_FALSE(d.wheelPedals());
}

TEST_CASE("shell: a wheel's H-shifter on a manual: the lever at once with its clutch pedal; sought without; three modes",
          "[shell][input]")
{
    Driver d;                                                       // the default: ClutchMode::shifter
    CHECK(clutchModeOf(d.settings()) == ClutchMode::shifter);
    CHECK(d.gearbox() == Gearbox::manual);
    // a gate with a clutch pedal: the lever at once, no seek (no shift presses)
    const int ups = d.frame().shiftUp;
    d.shifterGate(3, true);
    CHECK(run(d, 0.1).lever == 3);
    CHECK(d.frame().shiftUp == ups);
    // in a gate the paddles do nothing, as in a car
    d.press(Action::shiftUp);
    CHECK(run(d, 0.1).shiftUp == ups);
    // out of every gate: neutral, and the paddles shift for you again
    d.shifterGate(0, true);
    CHECK(run(d, 0.1).lever == 0);
    d.press(Action::shiftUp);
    CHECK(run(d, 0.1).shiftUp == ups + 1);
    // the wheel unplugged mid-drive: the lever to neutral
    d.shifterGate(2, true);
    CHECK(run(d, 0.1).lever == 2);
    d.release(Source::wheel);
    CHECK(run(d, 0.1).lever == 0);
    // a wheel with no clutch pedal: the gate sought, and said
    d.shifterGate(2, false);
    CHECK(run(d, 0.1).lever == 0);
    CHECK(d.gateSought());
    d.shifterGate(0, false);
    CHECK_FALSE(d.gateSought());
    // Automatic: the gate sought (today's behaviour), the lever 0
    DriverSettings s = d.settings();
    setClutchMode(s, ClutchMode::automatic);
    d.setSettings(s);
    CHECK(clutchModeOf(d.settings()) == ClutchMode::automatic);
    d.shifterGate(4, true);
    CHECK(run(d, 0.1).lever == 0);
    // Yours: the gate is the lever (and the keys move it too)
    setClutchMode(s, ClutchMode::yours);
    d.setSettings(s);
    d.shifterGate(4, true);
    CHECK(run(d, 0.1).lever == 4);
    d.press(Action::gear2);
    CHECK(run(d, 0.1).lever == 2);
    // back to the shifter mode: the lever of the mode before let go
    setClutchMode(s, ClutchMode::shifter);
    d.setSettings(s);
    CHECK(run(d, 0.1).lever == 0);
    // a sequential or a dual clutch: the gate sought, whatever the mode
    d.setGearbox(Gearbox::shifts);
    d.shifterGate(3, true);
    CHECK(run(d, 0.1).lever == 0);
    CHECK(d.gateLever() == 0);
}

// The engine card (the owner's ruling, 29 Nov: "allow Claude to start and stop the engine"): Claude's press of the start
// key is its own source through the Driver, never a second writer of the ignition, over the stand-in engine. Each check
// names the edit it fails under.
TEST_CASE("shell: Claude's start key: a tap starts, a hold stops, words for a refusal, never against the owner",
          "[shell][input][assistant]")
{
    player::TonePlayer tone;
    tone.prepare(48000.0, 256);
    Controls controls(tone, tone);
    std::vector<float> l(800), r(800);
    const auto frames = [&](int n) {
        for (int i = 0; i < n; ++i)
        {
            controls.tick(1.0f / 60.0f);
            tone.process(l.data(), r.data(), 800);
        }
    };
    // frames until the engine says `state`, 5 s at most
    const auto until = [&](const char* state) {
        for (int i = 0; i < 300 && controls.engineState() != state; ++i)
            frames(1);
        return controls.engineState();
    };
    std::string why;

    // (i) no frame has ticked (a minimised window cannot crank): refused, nothing pressed (the stillness check)
    CHECK(controls.assistantPress(true, why) == 0);
    CHECK(why.find("minimised") != std::string::npos);
    frames(5);
    REQUIRE(controls.engineState() == "stopped");

    // (a) a tap starts a stopped engine (the press removed); (e) the status line names Claude (the note removed): what
    // it pressed at once, "started" only once the engine runs
    const std::uint64_t start = controls.assistantPress(true, why);
    REQUIRE(start != 0);
    CHECK(controls.status().find("Claude pressed start") != std::string::npos);
    frames(1);
    CHECK(controls.frame().ignition == 2);
    CHECK(controls.status().find("started") == std::string::npos);
    CHECK(until("running") == "running");
    frames(1);
    CHECK(controls.status().find("Claude started the engine") != std::string::npos);
    CHECK(controls.pressOutcome(start) == "done");
    CHECK(controls.engineRpm() > 100.0);
    // (f) already running: words, no press (the state check removed)
    CHECK(controls.assistantPress(true, why) == 0);
    CHECK(why == "already running");

    // (h) a stop let go early (the tool's call cancelled): no press left, the engine as it was (the release removed)
    const std::uint64_t early = controls.assistantPress(false, why);
    REQUIRE(early != 0);
    frames(10);
    controls.assistantRelease(early);
    controls.assistantRelease(early);   // idempotent
    CHECK(controls.pressOutcome(early) == "done");
    frames(90);
    CHECK(controls.frame().ignition == 1);
    CHECK(controls.engineState() == "running");

    // (b) held offHold, it stops (the hold shortened to a tap); (f) already stopped
    const std::uint64_t stop = controls.assistantPress(false, why);
    REQUIRE(stop != 0);
    CHECK(controls.status().find("Claude is stopping the engine") != std::string::npos);
    CHECK(until("stopped") == "stopped");
    frames(1);
    CHECK(controls.status().find("Claude stopped the engine") != std::string::npos);
    CHECK(controls.pressOutcome(stop) == "done");
    CHECK(controls.assistantPress(false, why) == 0);
    CHECK(why == "already stopped");

    // (k) a text field has the keyboard (the chat's own line, where the owner asks): Claude's press is not the
    // keyboard's, so it starts all the same and the field keeps the keyboard (a refusal for typing put back)
    controls.setTyping(true);
    const std::uint64_t typed = controls.assistantPress(true, why);
    CHECK(typed != 0);
    CHECK(until("running") == "running");
    CHECK(controls.typing());
    controls.setTyping(false);
    // the tone, still turning from the stop, catches within the tap: until the key is up a stop is no new press, and
    // is told so (the refusal removed: the stop does nothing and the engine runs on). Claude's tap let go first (while
    // it is down a stop is told that), the key's startLeast still on
    for (int i = 0; i < 60 && controls.pressOutcome(typed) == "pressing"; ++i)
        frames(1);
    CHECK(controls.frame().ignition == 2);
    CHECK(controls.assistantPress(false, why) == 0);
    CHECK(why.find("has not come up") != std::string::npos);
    for (int i = 0; i < 60 && controls.frame().ignition == 2; ++i)
        frames(1);
    REQUIRE(controls.assistantPress(false, why) != 0);
    REQUIRE(until("stopped") == "stopped");

    // (g) the owner presses start while Claude's press is down: Claude's is let go, "taken" (the take removed)
    const std::uint64_t taken = controls.assistantPress(true, why);
    REQUIRE(taken != 0);
    CHECK(controls.key(key::kReturn, true));
    frames(1);
    CHECK(controls.pressOutcome(taken) == "taken");
    CHECK_FALSE(controls.engineState() == "stopped");   // the owner's own press cranks it
    CHECK(controls.status().find("the owner took the key") != std::string::npos);   // (the line's outcome for it)
    CHECK(controls.status().find("Claude started") == std::string::npos);
    controls.key(key::kReturn, false);
    CHECK(until("running") == "running");

    // (c) the owner holds the start key: refused, the ignition the owner's (the hold check removed)
    CHECK(controls.key(key::kReturn, true));
    frames(2);
    CHECK(controls.assistantPress(false, why) == 0);
    CHECK(why == "the owner is holding the start key");
    controls.key(key::kReturn, false);
    frames(2);
}

namespace
{
    // An engine that cranks and never catches: the tone's telemetry, its state always off.
    struct DeadEngine : TelemetrySource
    {
        explicit DeadEngine(const TelemetrySource& tone) : tone_(tone), state_(tone.findValue(telemetry::kState)) {}
        int findValue(std::string_view name) const override { return tone_.findValue(name); }
        double value(int handle) const override { return handle == state_ ? 0.0 : tone_.value(handle); }
        float outputPeak() const override { return tone_.outputPeak(); }
        const TelemetrySource& tone_;
        int state_;
    };
}

// The lead's mend (30 Nov): the state tells Claude's stop from a crank, a second call during either of Claude's presses
// is told its press is still down, and the status line says what came of the press (did not start; the owner took it).
TEST_CASE("shell: Claude's start key: a stop's hold is stopping, a second press is still down, the line says what came of it",
          "[shell][input][assistant]")
{
    player::TonePlayer tone;
    tone.prepare(48000.0, 256);
    std::vector<float> l(800), r(800);
    std::string why;

    SECTION("the stop's hold and the start's tap")
    {
        Controls controls(tone, tone);
        const auto frames = [&](int n) {
            for (int i = 0; i < n; ++i)
            {
                controls.tick(1.0f / 60.0f);
                tone.process(l.data(), r.data(), 800);
            }
        };
        const auto until = [&](const char* state) {
            for (int i = 0; i < 300 && controls.engineState() != state; ++i)
                frames(1);
            return controls.engineState();
        };
        frames(5);
        // (m) during the start's tap a second call, start or stop, is told Claude's press is still down
        REQUIRE(controls.assistantPress(true, why) != 0);
        frames(1);
        CHECK(controls.assistantPress(true, why) == 0);
        CHECK(why == "Claude's press of the start key is still down");
        CHECK(controls.assistantPress(false, why) == 0);
        CHECK(why == "Claude's press of the start key is still down");
        REQUIRE(until("running") == "running");
        frames(30);

        // (l) during the stop's hold on a running engine: "stopping", never "starting" (get_status reads this word); a
        // second call, start or stop, is told Claude's press is still down
        const std::uint64_t stop = controls.assistantPress(false, why);
        REQUIRE(stop != 0);
        for (int i = 0; i < 30; ++i)   // half the hold
        {
            frames(1);
            CHECK(controls.engineState() == "stopping");
        }
        CHECK(controls.frame().ignition == 2);   // the key down, as a crank's would be
        CHECK(controls.assistantPress(false, why) == 0);
        CHECK(why == "Claude's press of the start key is still down");
        CHECK(controls.assistantPress(true, why) == 0);
        CHECK(why == "Claude's press of the start key is still down");
        CHECK(controls.status().find("Claude is stopping the engine") != std::string::npos);
        CHECK(controls.status().find("stopped") == std::string::npos);
        CHECK(until("stopped") == "stopped");
        frames(1);
        CHECK(controls.status().find("Claude stopped the engine") != std::string::npos);
    }

    SECTION("a crank that does not catch: the line says it did not start")
    {
        DeadEngine dead(tone);
        Controls controls(tone, dead);
        const auto frames = [&](int n) {
            for (int i = 0; i < n; ++i)
            {
                controls.tick(1.0f / 60.0f);
                tone.process(l.data(), r.data(), 800);
            }
        };
        frames(5);
        REQUIRE(controls.engineState() == "stopped");
        const std::uint64_t start = controls.assistantPress(true, why);
        REQUIRE(start != 0);
        CHECK(controls.status().find("Claude pressed start") != std::string::npos);
        // the crank: crankMax at the most, then the engine's state a moment to follow
        frames(static_cast<int>(60.0f * (DriverSettings{}.crankMax + Controls::kOutcomeSeconds + 0.5f)));
        CHECK(controls.frame().ignition != 2);
        CHECK(controls.engineState() == "stopped");
        CHECK(controls.status().find("the engine did not start") != std::string::npos);
        CHECK(controls.status().find("started the engine") == std::string::npos);
        CHECK(controls.pressOutcome(start) == "done");
    }
}

// The simulator tests for a stall only in a vehicle (sim/ecu/ecu.fm, as the reference does): on the BENCH an engine that
// has stopped goes on saying it runs, and its start key does nothing until the ignition has been off (N3, 23 Dec). Seen
// here, by its crank standing still, and switched off. An engine of that kind: it says 2 until it is switched off.
namespace
{
    struct BenchEngine final : ControlSink, TelemetrySource
    {
        double state = 0.0, speed = 0.0, idle = 0.0;
        int cranked = 0;            // starts from rest
        int late = 0;               // frames the engine takes to hear the key (the audio's blocks)
        std::vector<int> keys;      // the ignition of every frame
        void setControls(const ControlsFrame& f) override
        {
            keys.push_back(f.ignition);
            const int heard = keys.size() > static_cast<std::size_t>(late) ? keys[keys.size() - 1 - static_cast<std::size_t>(late)] : 1;
            if (heard == 0)
                state = speed = 0.0;
            else if (heard == 2 && state == 0.0)
            {
                state = 2.0;
                speed = 80.0;
                ++cranked;
            }
        }
        int findValue(std::string_view name) const override
        {
            return name == telemetry::kState ? 0 : name == telemetry::kSpeed ? 1 : name == telemetry::kIdle ? 2 : -1;
        }
        double value(int handle) const override { return handle == 0 ? state : handle == 1 ? speed : handle == 2 ? idle : 0.0; }
        float outputPeak() const override { return 0.0f; }
    };

    struct BenchRig
    {
        BenchEngine engine;
        Controls controls{ engine, engine };
        void frames(int n)
        {
            for (int i = 0; i < n; ++i)
                controls.tick(1.0f / 60.0f);
        }
        void tap()
        {
            controls.key(key::kReturn, true);
            frames(6);
            controls.key(key::kReturn, false);
            frames(30);
        }
        void running()
        {
            tap();
            REQUIRE(engine.state == 2.0);
            REQUIRE(engine.cranked == 1);
        }
    };
}

TEST_CASE("shell: an engine that says it runs and stands still has stalled: it is switched off, and a tap starts it again",
          "[shell][input][stall]")
{
    for (const int late : { 0, 12 })                        // (12 frames: a fifth of a second of audio in between)
    {
        INFO("the engine hears the key " << late << " frames late");
        BenchRig rig;
        rig.running();
        rig.engine.late = late;
        rig.engine.speed = 0.0;                             // stalled, and it goes on saying 2
        rig.frames(30);
        CHECK(rig.engine.state == 0.0);
        CHECK(rig.controls.engineState() == "stopped");
        rig.tap();
        CHECK(rig.engine.state == 2.0);
        CHECK(rig.engine.cranked == 2);
        CHECK(rig.controls.engineState() == "running");
    }
}

TEST_CASE("shell: a stalled engine's start key: pressed before it is off it cranks it; down since before the stall it does not",
          "[shell][input][stall]")
{
    SECTION("a tap while the engine has not heard it is off yet")
    {
        BenchRig rig;
        rig.running();
        rig.engine.late = 30;
        rig.engine.speed = 0.0;
        rig.frames(10);                                     // seen, and the engine has not heard
        REQUIRE(rig.engine.state == 2.0);
        rig.controls.key(key::kReturn, true);
        rig.frames(3);
        rig.controls.key(key::kReturn, false);
        rig.frames(90);
        CHECK(rig.engine.cranked == 2);
        CHECK(rig.engine.state == 2.0);
    }
    SECTION("held to stop it, and it stalls under the hold")
    {
        BenchRig rig;
        rig.running();
        rig.controls.key(key::kReturn, true);
        rig.frames(20);
        rig.engine.speed = 0.0;
        rig.frames(60);                                     // still held
        CHECK(rig.engine.state == 0.0);
        rig.controls.key(key::kReturn, false);
        rig.frames(60);
        CHECK(rig.engine.state == 0.0);
        CHECK(rig.engine.cranked == 1);
        rig.tap();                                          // and the next press is a press
        CHECK(rig.engine.cranked == 2);
    }
}

TEST_CASE("shell: an engine that turns is never switched off for a stall: slow, for a moment at rest, or its speed unknown",
          "[shell][input][stall]")
{
    BenchRig rig;
    rig.running();
    const auto neverOff = [&] { return std::count(rig.engine.keys.begin(), rig.engine.keys.end(), 0) == 0; };
    rig.engine.speed = 2.5;                                 // slow, and turning
    rig.frames(120);
    rig.engine.speed = -2.5;
    rig.frames(120);
    for (int i = 0; i < 20; ++i)                            // through rest for less than a tenth of a second, again and again
    {
        rig.engine.speed = 0.0;
        rig.frames(5);
        rig.engine.speed = 30.0;
        rig.frames(1);
    }
    rig.engine.speed = std::numeric_limits<double>::quiet_NaN();
    rig.frames(60);
    CHECK(neverOff());
    CHECK(rig.engine.state == 2.0);
}

TEST_CASE("shell: a stalled engine is stopped to the assistant too, and its start is a press", "[shell][input][stall][assistant]")
{
    BenchRig rig;
    rig.running();
    rig.engine.late = 60;                                   // the engine not off yet: the shell's own word
    rig.engine.speed = 0.0;
    rig.frames(10);
    REQUIRE(rig.engine.state == 2.0);
    CHECK(rig.controls.engineState() == "stopped");
    std::string why;
    CHECK(rig.controls.assistantPress(false, why) == 0);
    CHECK(why == "already stopped");
    CHECK(rig.controls.assistantPress(true, why) != 0);
    rig.frames(150);
    CHECK(rig.engine.cranked == 2);
    CHECK(rig.controls.engineState() == "running");
}

// The mode button's DYNO sent no speed for the dyno to hold, so it held 0: a running engine was dragged to rest at the
// click, on the button's way from BENCH back to DRIVE (H2, 23 Dec). It holds the speed the engine has as it is pressed.
TEST_CASE("shell: DYNO holds the speed the engine has as the mode is asked, never under its idle", "[shell][input][dyno]")
{
    Driver d;
    EngineSeen seen;
    seen.running = true;
    seen.speed = 310.0f;
    seen.idle = 80.0f;
    CHECK(run(d, 0.1, seen).dynoSpeed == 0.0f);             // DRIVE: nothing to hold, and no new frame at each ripple
    d.setMode(0);
    CHECK(run(d, 0.1, seen).dynoSpeed == 0.0f);
    d.setMode(kModeDyno);
    CHECK(d.advance(1.0f / 60.0f, seen).mode == kModeDyno);
    CHECK(d.frame().dynoSpeed == Approx(310.0));            // in the frame that says DYNO, not a frame later
    seen.speed = 330.0f;                                    // the crank's own ripple, a load coming: the hold stays
    CHECK(run(d, 1.0, seen).dynoSpeed == Approx(310.0));
    // round again at another speed: that one
    d.setMode(1);
    CHECK(run(d, 0.1, seen).dynoSpeed == 0.0f);
    d.setMode(kModeDyno);
    CHECK(run(d, 0.1, seen).dynoSpeed == Approx(330.0));
    // slower than its idle at the press (a dip, an idle hunting): the idle
    d.setMode(0);
    seen.speed = 60.0f;
    run(d, 0.1, seen);
    d.setMode(kModeDyno);
    CHECK(run(d, 0.1, seen).dynoSpeed == Approx(80.0));
    // stopped in DYNO, and started again there: at the idle it now has
    seen.running = false;
    seen.speed = 0.0f;
    seen.idle = 95.0f;
    CHECK(run(d, 0.1, seen).dynoSpeed == Approx(95.0));
    seen.running = true;
    seen.speed = 58.0f;                                     // as it catches
    seen.idle = 90.0f;
    CHECK(run(d, 0.5, seen).dynoSpeed == Approx(95.0));
    // an engine whose idle was not known until it ran
    Driver late;
    late.setMode(kModeDyno);
    CHECK(run(late, 0.1).dynoSpeed == 0.0f);
    CHECK(run(late, 0.1, seen).dynoSpeed == Approx(90.0));
}

TEST_CASE("shell: the Controls read the crank's speed and the idle's for DYNO", "[shell][input][dyno]")
{
    BenchRig rig;
    rig.running();                                          // at 80 rad/s
    rig.engine.idle = 90.0;
    rig.frames(2);
    rig.controls.driver().setMode(kModeDyno);
    rig.frames(2);
    CHECK(rig.controls.frame().dynoSpeed == Approx(90.0));
    rig.controls.driver().setMode(0);
    rig.engine.speed = 250.0;
    rig.frames(2);
    rig.controls.driver().setMode(kModeDyno);
    rig.frames(2);
    CHECK(rig.controls.frame().dynoSpeed == Approx(250.0));
}
