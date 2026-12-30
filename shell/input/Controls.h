// shell/input/Controls.h: the application's one set of controls. It owns the Driver and the key bindings, takes what
// a Panel's own controls ask for (PanelControls, through AppServices), and once a frame reads what the engine says,
// advances the Driver and sends the merged frame to the engine. No SDL: shell/input/SdlInput.h turns SDL's events
// into the calls below, and the headless script makes the same calls. UI thread only.
#pragma once

#include "input/Driver.h"
#include "input/Keys.h"
#include "tee/app/Sources.h"

#include <chrono>
#include <cstdint>
#include <string>
#include <vector>

namespace tee::input
{
    class Controls
    {
    public:
        // The sink takes the frames; the telemetry answers "is it running" and "which gear". Both outlive this.
        Controls(ControlSink&, const TelemetrySource&);

        // Another engine plays from now on (the handles are looked up again).
        void retarget(ControlSink&, const TelemetrySource&);

        Driver& driver() noexcept { return driver_; }
        std::vector<Binding>& bindings() noexcept { return bindings_; }

        // A key went down or came up. True: it is bound and the driver took it. False: not bound, or a text field has
        // the keyboard (then nothing is taken).
        bool key(int key, bool down);

        // A text field has the keyboard: until it says false again no key drives the car (what the keyboard held is
        // let go at once).
        void setTyping(bool typing);
        bool typing() const noexcept { return typing_; }

        // The window lost the keyboard: the keys are let go.
        void focusLost();

        // What a Panel's own controls ask for (AppServices::panelControls).
        void panel(const PanelControls&);

        // Once a frame: dt seconds on, the frame sent.
        void tick(float dt);

        // The frame last sent.
        const ControlsFrame& frame() const noexcept { return driver_.frame(); }

        // The line AppServices::status answers; the application sets it when it changes.
        void setStatus(std::string status) { status_ = std::move(status); }
        // The line, and after it what the gearbox asks of the driver (an eighteen-speed: the clutch is theirs).
        std::string status() const;

        // ---- the assistant's start key (the engine card: the owner's ruling, 29 Nov) ----------------------------------
        // Claude presses the start key as its own source (Source::assistant), as a person's Return is pressed, so the
        // Driver's tap-to-start and its "hold: stop" do the rest; nothing else writes the ignition. Main thread only.
        // A press: a tap to start (let go after kTapSeconds), the start held offHold to stop (let go after it). Refused,
        // 0 with `why` in words and nothing pressed: another source holds the start key; the window does not tick
        // (no frame for kStillSeconds: a minimised window cannot crank); the engine is already where it was asked, or
        // already starting or stopping; a press of Claude's already down (its start's tap or its stop's hold); a stop
        // while the key is not up yet from the last press (no new press to the Driver). A text field having the keyboard
        // refuses nothing (the chat's own line holds it while the owner asks there: the lead's ruling). The status line
        // says what Claude pressed at once, and what came of it once the engine says so.
        static constexpr float kTapSeconds = 0.1f;
        static constexpr double kStillSeconds = 0.5;
        // after Claude's press is let go and no crank goes on, how long the engine's state has to follow before the line
        // says the press did not start (or stop) it
        static constexpr float kOutcomeSeconds = 0.5f;
        // a crank slower than this (rad/s) stands still: the simulator's own bound for an engine that has run down
        // (sim/ecu/ecu.fm); and how long it stands, said to be running, before it has stalled (the ECU's 0.08 s and a frame)
        static constexpr double kRestSpeed = 2.0;
        static constexpr float kStallSeconds = 0.1f;
        std::uint64_t assistantPress(bool start, std::string& why);
        // Let go of that press now (idempotent; any token: nothing).
        void assistantRelease(std::uint64_t token);
        // "pressing", "done" (let go: its time out, or released), "taken" (another source pressed start meanwhile, and
        // Claude's press was let go); "" for a token that is not the last press.
        std::string pressOutcome(std::uint64_t token) const;
        // "starting" (cranking, or Claude's start tap down), "stopping" (Claude's stop held: the start key held offHold on
        // a running engine), "running" (the engine says so: a key held on a running engine cranks nothing), "stopped";
        // and the crank's speed in rpm (NaN when there is no engine to read).
        std::string engineState() const;
        double engineRpm() const;

        // The services a Panel is made with. They hold `this`: the Controls outlive the Panel.
        AppServices services();

        // The gearbox a build's fields say the presses drive (Driver.h's Gearbox).
        static Gearbox gearboxOf(const ParamSource& params);
        // The build's gearbox as sim/vehicle/vspec.fm numbers it (VEH_*), -1 for the reference's car (car.model 0).
        static int boxKindOf(const ParamSource& params);
        // What the automatic clutch means for the gearbox loaded: a line for the setting's row and the F9 item.
        std::string clutchLine() const;

    private:
        ControlSink* sink_;
        const TelemetrySource* telemetry_;
        int stateHandle_ = -1, gearHandle_ = -1, drivenHandle_ = -1, carSpeedHandle_ = -1;
        const ParamSource* params_ = nullptr;           // the build's fields, where the source has them
        int boxKind_ = -1;                              // boxKindOf, as last read
        int shiftHandle_ = -1;                          // car.shift (3: a gear refused)
        bool refused_ = false, inGearAtRest_ = false;
        Driver driver_;
        std::vector<Binding> bindings_;
        std::string status_;
        bool typing_ = false;
        int speedHandle_ = -1;                          // engine.speed (rad/s)
        int idleHandle_ = -1;                           // engine.idle (rad/s)
        // the engine says it runs and its crank stands still: for how long (-1: it turns), and long enough to be a stall
        float stoodFor_ = -1.0f;
        bool stalled_ = false;
        // the assistant's press (one at a time), and when a frame last ticked
        enum class PressState : std::uint8_t { none, pressing, done, taken };
        PressState pressState_ = PressState::none;
        std::uint64_t pressToken_ = 0, nextToken_ = 0;
        float pressHeld_ = 0.0f, pressHold_ = 0.0f;
        bool pressStart_ = true;                        // the press is a start's tap (or a stop's hold)
        std::string claudeNote_;                        // the status line's words for Claude's press (status())
        float claudeNoteLeft_ = 0.0f;
        bool watching_ = false;                         // the press's outcome not yet said (watchPress)
        float watchFor_ = 0.0f;                         // how long the engine has stayed where it was
        void watchPress(float dt);
        std::chrono::steady_clock::time_point lastTick_{};
        bool ticked_ = false;
        std::string statusParts() const;
        // the Panel's controls as last seen
        int panelUp_ = 0, panelDown_ = 0, panelLever_ = 0;
        bool panelLeverSet_ = false;
    };
}
