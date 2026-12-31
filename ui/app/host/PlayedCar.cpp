#include "app/host/PlayedCar.h"

#include "tee/Denormals.h"
#include "tee/Instance.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <string>

namespace tee::ui
{
    namespace
    {
        constexpr double kRate = 48000.0;
        constexpr int kBlock = 64;       // four of the simulator's 16-sample control steps
        constexpr int kSettle = 8;       // blocks before the gears are read
        constexpr double kModeDrive = 1.0, kIgnitionStart = 2.0;

        using Spec = std::vector<std::pair<std::size_t, std::vector<unsigned char>>>;
        Spec specOf(const tee::Sim& sim, const tee::Build& build)
        {
            Spec spec;
            const auto& all = sim.fields().all();
            for (std::size_t i = 0; i < all.size(); ++i)
                if (all[i].block == "spec" && !build.values(static_cast<int>(i)).empty())
                {
                    std::vector<unsigned char> bytes = build.bytes(static_cast<int>(i));
                    bytes.resize(std::min(bytes.size(), all[i].size));
                    spec.emplace_back(all[i].offset, std::move(bytes));
                }
            return spec;
        }

        // One instance, begun and ended with this.
        class Probe
        {
        public:
            Probe(const tee::Sim& sim, const Spec& spec) : sim_(sim), instance_(sim.module())
            {
                sim_.writeDefaults(instance_.data());
                writeSpec(spec);
                sim_.init()(instance_.data(), static_cast<float>(kRate));
                writeSpec(spec);        // (init may have set the Spec's memory from its own idea)
                auto* const data = static_cast<unsigned char*>(instance_.data());
                for (const Section& s : sim_.fields().sections())
                {
                    std::int32_t rev = 0;
                    std::memcpy(&rev, data + s.revOffset, sizeof rev);
                    ++rev;
                    std::memcpy(data + s.revOffset, &rev, sizeof rev);
                }
            }
            ~Probe() { sim_.end()(instance_.data()); }
            Probe(const Probe&) = delete;
            Probe& operator=(const Probe&) = delete;

            void run(int blocks)
            {
                std::array<float, kBlock> left{}, right{};
                for (int i = 0; i < blocks; ++i)
                    sim_.process()(instance_.data(), left.data(), right.data(), kBlock);
            }
            // A field of the state; one the program lacks makes the answer unknown.
            double get(const std::string& path)
            {
                Schema::Handle h;
                std::string error;
                if (sim_.schema().find(path, h, error))
                    return instance_.read(h);
                lacks_ = true;
                return 0.0;
            }
            void set(const std::string& path, double v)
            {
                Schema::Handle h;
                std::string error;
                if (sim_.schema().find(path, h, error))
                    instance_.write(h, v);
                else
                    lacks_ = true;
            }
            bool lacks() const noexcept { return lacks_; }

        private:
            void writeSpec(const Spec& spec)
            {
                auto* const data = static_cast<unsigned char*>(instance_.data());
                for (const auto& [offset, bytes] : spec)
                    std::memcpy(data + offset, bytes.data(), bytes.size());
            }

            const tee::Sim& sim_;
            tee::Instance instance_;
            bool lacks_ = false;
        };

        PlayedCar ask(const tee::Sim& sim, const Spec& spec)
        {
            const ScopedFlushDenormals flush;
            Probe p(sim, spec);
            p.set("ctl.mode", kModeDrive);
            p.set("ctl.ignition", kIgnitionStart);
            p.run(kSettle);

            PlayedCar car;
            car.drive = PlayedCar::Drive::gears;
            const auto element = [](const std::string& array, int i) { return array + "[" + std::to_string(i) + "]"; };
            const auto tyres = [&](const std::string& path) { return p.get(path + ".roll"); };
            if (p.get("car.model") < 0.5)
            {
                // The reference's car keeps its ratios in its code and in its state only the one that is in: so each gear is
                // put in, and the ratio it then plays read.
                const int n = static_cast<int>(p.get("car.nGears"));
                for (int g = 1; g <= n && !p.lacks(); ++g)
                {
                    p.set("car.gear", g);
                    p.run(1);
                    car.overall.push_back(p.get("car.G"));
                }
                car.radius = p.get("car.radius");
                car.drag = 0.6 * p.get("car.cdA");     // (car.fm, road: half of an air of 1.2 kg/m^3, whatever env says)
                car.roll = p.get("car.roll");
                const double weight = 9.81 * p.get("car.mass");
                car.grip = p.get("car.grip") / weight;
                car.finalDrive = p.get("car.finalDrive");
                p.set("car.gear", -1.0);
                p.run(1);
                car.reverse = std::fabs(p.get("car.G"));
                car.clutch = p.get("car.cap");
                car.wheelInertia = 0.25 * p.get("car.jW");
                car.braking = p.get("car.brakeMax") / (weight * car.radius);
                car.air = p.get("spec.env.pressure") / (287.05 * p.get("spec.env.temperature"));   // (Car::takeSpec)
            }
            else if (p.get("car.bikeOn") > 0.5)
            {
                const int n = static_cast<int>(p.get("car.b1.box.n"));
                const double ends = p.get("car.b1.box.primary") * p.get("car.b1.box.chain");
                for (int g = 0; g < n; ++g)
                    car.overall.push_back(ends * p.get(element("car.b1.box.r", g)));
                car.radius = p.get("car.b1.radius");
                car.drag = p.get("car.b1.dragK");
                car.roll = tyres("car.b1.front") + tyres("car.b1.rear");
                car.efficiency = p.get("car.b1.eff");
                car.rollGrowth = 0.00005102;           // (tyre.fm, Tyre::step: how a tyre's rolling grows)
            }
            else
            {
                const double fd = p.get("car.m1.box.fd");
                if (std::lround(p.get("car.m1.box.kind")) == 4)
                {
                    car.drive = PlayedCar::Drive::belt;
                    car.overall = { fd * p.get("car.m1.box.cvtLo"), fd * p.get("car.m1.box.cvtHi") };
                    car.held = 0.9 * p.get("car.m1.redW");   // (gearbox.fm, the belt's target with the pedal at 1)
                }
                else
                    for (int g = 0; g < static_cast<int>(p.get("car.m1.box.n")); ++g)
                        car.overall.push_back(fd * p.get(element("car.m1.box.r", g)));
                car.radius = p.get("car.m1.radius");
                car.drag = p.get("car.m1.dragK");
                for (int i = 0; i < 4; ++i)
                    car.roll += tyres(element("car.m1.tyre", i));
                car.efficiency = p.get("car.m1.eff");
                car.rollGrowth = 0.00005102;
            }
            const bool sound = !p.lacks() && car.radius > 0.0
                               && std::all_of(car.overall.begin(), car.overall.end(), [](double r) { return std::isfinite(r) && r > 0.0; });
            return sound ? car : PlayedCar{};
        }
    }

    ServiceCar::~ServiceCar()
    {
        {
            const std::lock_guard<std::mutex> lock(mutex_);
            stop_ = true;
        }
        wake_.notify_all();
        if (thread_.joinable())
            thread_.join();
    }

    int ServiceCar::asked() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return asked_;
    }

    std::thread::id ServiceCar::askedOn() const
    {
        const std::lock_guard<std::mutex> lock(mutex_);
        return askedOn_;
    }

    void ServiceCar::work()
    {
        std::unique_lock<std::mutex> lock(mutex_);
        for (;;)
        {
            wake_.wait(lock, [&] { return stop_ || (question_ != answered_ && askSim_ != nullptr); });
            if (stop_)
                return;
            const std::uint64_t question = question_;
            std::shared_ptr<tee::Sim> sim = std::move(askSim_);
            askSim_.reset();
            const Spec spec = std::move(askSpec_);
            askSpec_.clear();
            lock.unlock();
            PlayedCar car = ask(*sim, spec);
            car.answer = question;
            sim.reset();
            lock.lock();
            answer_ = std::move(car);
            answered_ = question;
            ++asked_;
            askedOn_ = std::this_thread::get_id();
            done_.notify_all();
        }
    }

    void ServiceCar::follow(const std::shared_ptr<tee::Sim>& sim)
    {
        if (sim_ == nullptr || sim == sim_)
            return;
        sim_.reset();
        car_ = {};
        first_ = wanted_ + 1;          // (an answer still on its way is that program's: never drawn)
        shown_ = wanted_;
        const std::lock_guard<std::mutex> lock(mutex_);
        askSim_.reset();               // (a question not yet begun is not asked)
        answered_ = question_;
    }

    const PlayedCar& ServiceCar::of(const std::shared_ptr<tee::Sim>& sim, const tee::Build& build)
    {
        // (a program compiled with the checks plays for one host at a time, Sim.h: it is not asked)
        if (sim == nullptr || sim->options().checks)
        {
            follow(nullptr);
            return car_;
        }
        if (const std::uint64_t hash = build.hash(); sim != sim_ || hash != hash_)
        {
            ++wanted_;
            if (sim != sim_)
            {
                car_ = {};             // (another program: what it plays is not known by what the last one did)
                first_ = wanted_;
            }
            sim_ = sim;
            hash_ = hash;
            Spec spec = specOf(*sim, build);
            {
                const std::lock_guard<std::mutex> lock(mutex_);
                askSim_ = sim;
                askSpec_ = std::move(spec);
                question_ = wanted_;
            }
            if (!thread_.joinable())
                thread_ = std::thread([this] { work(); });
            wake_.notify_all();
        }
        if (shown_ != wanted_)
        {
            std::unique_lock<std::mutex> lock(mutex_);
            if (answers_ == Answers::waited)
                done_.wait(lock, [&] { return answered_ == wanted_; });
            // (an answer to an earlier question than the last is a drag's: newer than what is shown, and drawn)
            if (answered_ > shown_ && answered_ >= first_)
            {
                car_ = answer_;
                shown_ = answered_;
            }
        }
        car_.current = car_.known() && shown_ == wanted_;
        return car_;
    }
}
