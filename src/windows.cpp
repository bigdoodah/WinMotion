// SPDX-FileCopyrightText: 2026 Fritchii contributors
// SPDX-License-Identifier: GPL-3.0-or-later
#include "backend.hpp"

#include <condition_variable>
#include <utility>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Devices.Sensors.h>
#include <winrt/Windows.Graphics.Display.h>

namespace winmotion::detail {
namespace {
using namespace std::chrono_literals;
using namespace winrt::Windows::Devices::Sensors;
using winrt::Windows::Graphics::Display::DisplayOrientations;

template<class F> struct OnExit {
    F f;
    ~OnExit() noexcept { f(); }
};
template<class F> OnExit(F) -> OnExit<F>;

template <class F> bool best_effort(F&& f) noexcept {
    try { f(); return true; } catch (...) { return false; }
}

std::array<double, 3> thresholds(const GyrometerDataThreshold& t) {
    return {t.XAxisInDegreesPerSecond(), t.YAxisInDegreesPerSecond(), t.ZAxisInDegreesPerSecond()};
}
std::array<double, 3> thresholds(const AccelerometerDataThreshold& t) {
    return {t.XAxisInGForce(), t.YAxisInGForce(), t.ZAxisInGForce()};
}
bool set_thresholds(const GyrometerDataThreshold& t, const Vec3& v) {
    bool ok = best_effort([&] { t.XAxisInDegreesPerSecond(v[0]); });
    ok = best_effort([&] { t.YAxisInDegreesPerSecond(v[1]); }) && ok;
    return best_effort([&] { t.ZAxisInDegreesPerSecond(v[2]); }) && ok;
}
bool set_thresholds(const AccelerometerDataThreshold& t, const Vec3& v) {
    bool ok = best_effort([&] { t.XAxisInGForce(v[0]); });
    ok = best_effort([&] { t.YAxisInGForce(v[1]); }) && ok;
    return best_effort([&] { t.ZAxisInGForce(v[2]); }) && ok;
}

template<class Sensor> class Configuration {
public:
    Configuration(Sensor sensor, bool landscape)
        : sensor_(std::move(sensor)), previous_interval_(sensor_.ReportInterval()),
          previous_transform_(landscape ? sensor_.ReadingTransform() :
                                          DisplayOrientations::None),
          landscape_(landscape) {}

    void apply(std::uint32_t interval, bool continuous, SensorInfo& info) {
        if (landscape_) {
            transform_touched_ = true;
            sensor_.ReadingTransform(DisplayOrientations::Landscape);
        }
        interval_touched_ = true;
        sensor_.ReportInterval(interval);
        info.configured_interval_ms = sensor_.ReportInterval();
        if (continuous) {
            best_effort([&] {
                auto t = sensor_.ReportThreshold();
                if (t) {
                    saved_thresholds_ = thresholds(t);
                    threshold_ = std::move(t);
                    info.continuous_requested = set_thresholds(threshold_, {});
                }
            });
        }
    }

    ~Configuration() {
        if (threshold_) set_thresholds(threshold_, saved_thresholds_);
        if (interval_touched_) best_effort([&] { sensor_.ReportInterval(previous_interval_); });
        if (transform_touched_) best_effort([&] { sensor_.ReadingTransform(previous_transform_); });
    }
    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;

private:
    Sensor sensor_;
    std::uint32_t previous_interval_;
    DisplayOrientations previous_transform_;
    bool landscape_;
    bool interval_touched_{}, transform_touched_{};
    decltype(std::declval<Sensor>().ReportThreshold()) threshold_{nullptr};
    Vec3 saved_thresholds_{};
};

class Wait {
public:
    void for_duration(std::stop_token stop, Clock::duration duration) {
        std::unique_lock lock(mutex_);
        cv_.wait_for(lock, stop, duration, [] { return false; });
    }
private:
    std::mutex mutex_;
    std::condition_variable_any cv_;
};
}

void run(const Options& options, std::shared_ptr<State> state, std::stop_token stop) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (const winrt::hresult_error& e) {
        state->configure(state->begin(Status::error), Status::error, {}, {},
                         static_cast<std::uint32_t>(e.code().value));
        return;
    }
    OnExit apartment{[] { winrt::uninit_apartment(); }};
    Wait wait;
    while (!stop.stop_requested()) {
        const auto session = state->begin(Status::discovering);
        SensorInfo gi, ai;
        try {
            auto gyro = Gyrometer::GetDefault();
            gi.detected = static_cast<bool>(gyro);
            auto accel = Accelerometer::GetDefault();
            ai.detected = static_cast<bool>(accel);
            if (gyro) gi.minimum_interval_ms = gyro.MinimumReportInterval();
            if (accel) ai.minimum_interval_ms = accel.MinimumReportInterval();
            if (!gyro || !accel) {
                state->configure(session, Status::missing, gi, ai);
            } else {
                const auto interval = std::max({gi.minimum_interval_ms, ai.minimum_interval_ms,
                    static_cast<std::uint32_t>(options.interval.count())});
                Configuration gyro_config(gyro, options.landscape);
                Configuration accel_config(accel, options.landscape);
                gyro_config.apply(interval, options.request_continuous_reports, gi);
                accel_config.apply(interval, options.request_continuous_reports, ai);
                state->configure(session, Status::waiting, gi, ai);
                // Revokers run before settings are restored. Late callbacks hold only State;
                // session IDs prevent a previous subscription from altering the next one.
                auto accel_events = accel.ReadingChanged(winrt::auto_revoke,
                    [state, session](const auto&, const auto& args) {
                        best_effort([&] {
                            auto r = args.Reading();
                            if (r) state->report(session, false,
                                {r.AccelerationX(), r.AccelerationY(), r.AccelerationZ()},
                                r.Timestamp().time_since_epoch().count(), Clock::now());
                        });
                    });
                auto gyro_events = gyro.ReadingChanged(winrt::auto_revoke,
                    [state, session](const auto&, const auto& args) {
                        best_effort([&] {
                            auto r = args.Reading();
                            if (r) state->report(session, true,
                                {r.AngularVelocityX(), r.AngularVelocityY(), r.AngularVelocityZ()},
                                r.Timestamp().time_since_epoch().count(), Clock::now());
                        });
                    });
                const auto deadline = Clock::now() + 30s;
                while (!stop.stop_requested() && Clock::now() < deadline &&
                       !state->read(Clock::now()).has_pair()) {
                    wait.for_duration(stop, 50ms);
                }
                // No retry on idle after the first pair. A quiet driver may be healthy.
                if (state->read(Clock::now()).has_pair()) {
                    while (!stop.stop_requested()) wait.for_duration(stop, 1h);
                } else {
                    state->configure(state->begin(Status::waiting), Status::waiting, gi, ai);
                }
            }
        } catch (const winrt::hresult_error& e) {
            state->configure(state->begin(Status::error), Status::error, gi, ai,
                             static_cast<std::uint32_t>(e.code().value));
        }
        wait.for_duration(stop, 3s);
    }
}
}
