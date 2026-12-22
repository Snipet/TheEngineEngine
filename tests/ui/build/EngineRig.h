// tests/ui/build/EngineRig.h: the real engine playing a build under a frame (IE-1): what the frame reads is what the player
// said at the last run(). A change of the document reaches the engine by follow(), as the application's does: LISTEN's
// listener is where the simulator puts it for the camera chosen, not where it was before the press.
#pragma once

#include "build/BuildKit.h"

#include "tee/EnginePlayer.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace tee::test::build
{
    struct PlayerTelemetry final : tee::TelemetrySource
    {
        const tee::EnginePlayer* player = nullptr;
        mutable std::vector<std::string> names;
        mutable std::vector<double> now;
        mutable std::map<std::string, int, std::less<>> ids;

        int findValue(std::string_view name) const override
        {
            if (const auto it = ids.find(name); it != ids.end())
                return it->second;
            const std::string full = "tel." + std::string(name);
            double v = 0.0;
            std::string error;
            int id = -1;
            if (player->read(full, v, error))
            {
                id = static_cast<int>(names.size());
                names.push_back(full);
                now.push_back(v);
            }
            ids.emplace(std::string(name), id);
            return id;
        }
        double value(int i) const override { return i < 0 || i >= static_cast<int>(now.size()) ? 0.0 : now[static_cast<std::size_t>(i)]; }
        float outputPeak() const override { return 0.2f; }
        void take()
        {
            std::string error;
            for (std::size_t i = 0; i < names.size(); ++i)
                if (double v = 0.0; player->read(names[i], v, error))
                    now[i] = v;
        }
    };

    struct PlayedEngine
    {
        std::unique_ptr<tee::EnginePlayer> player;
        PlayerTelemetry telemetry;
        std::string error;

        explicit PlayedEngine(Rig& rig) : player(tee::EnginePlayer::create(rig.sim, 48000.0, error)) { telemetry.player = player.get(); }

        // The build as it is now given to the engine; false: it is none the engine takes. What it lacks is said once.
        bool follow(const tee::Build& build, const std::string& name)
        {
            tee::EngineBuild parsed;
            std::string warnings;
            if (!tee::parseBuild(*player, build.save(), "doc", parsed, error, warnings, false))
                return false;
            if (!warnings.empty() && said_ != name)
                std::printf("  %s: %s\n", name.c_str(), warnings.c_str());
            said_ = name;
            tee::applyBuild(*player, parsed);
            return true;
        }
        // From rest, started and idling.
        bool start(const tee::Build& build, const std::string& name)
        {
            player->reset();
            if (!follow(build, name))
                return false;
            player->controls().ignition = tee::EnginePlayer::kIgnitionStart;
            player->controls().throttle = 0.0f;
            run(130);
            player->controls().ignition = tee::EnginePlayer::kIgnitionOn;
            run(130);
            return true;
        }
        void run(int blocks)
        {
            float left[256], right[256];
            for (int i = 0; i < blocks; ++i)
                player->process(left, right, 256);
            telemetry.take();
        }

    private:
        std::string said_;
    };
}
