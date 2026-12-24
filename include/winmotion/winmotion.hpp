// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <memory>

namespace winmotion {
using Clock = std::chrono::steady_clock;
using Vec3 = std::array<double, 3>;

enum class Status { stopped, unsupported, discovering, missing, waiting, ready, error };

struct Options {
    std::chrono::milliseconds interval{10};
    std::chrono::milliseconds gyro_timeout{100};
    bool landscape{true};
    bool request_continuous_reports{true};
};

struct SensorInfo {
    bool detected{};
    bool continuous_requested{}; // Driver accepted the request, not proof of a fixed rate.
    std::uint32_t minimum_interval_ms{};
    std::uint32_t configured_interval_ms{};
};

struct Snapshot {
    Status status{Status::stopped};
    SensorInfo gyro, accel;
    std::uint32_t hresult{};      // Last WinRT failure in this discovery attempt, if any.
    std::uint64_t session{};      // Changes on rediscovery and restart.
    std::uint64_t gyro_reports{}, accel_reports{}; // Accepted events, per session.
    std::int64_t gyro_ticks{}, accel_ticks{};       // WinRT timestamps, 100 ns ticks.
    Vec3 degrees_per_second{};   // Zero after gyro_timeout without new gyro progress.
    Vec3 gravity_units{};        // Last valid acceleration, including gravity.
    bool gyro_fresh{};
    bool has_pair() const noexcept { return gyro_reports != 0 && accel_reports != 0; }
};

const char* status_name(Status status) noexcept;

class Reader {
public:
    explicit Reader(Options options = {});
    ~Reader();
    Reader(const Reader&) = delete;
    Reader& operator=(const Reader&) = delete;
    // Call start/stop from one owner thread. snapshot() can run on other threads.
    void start();
    void stop();
    Snapshot snapshot() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Transforms native landscape readings into the recovered Lichii convention.
// Not used by the sensor backend. Other hosts can choose their own convention.
struct ControllerSample {
    std::array<float, 3> acceleration;
    std::array<float, 3> turns_per_second;
};
ControllerSample lichii_axes(const Snapshot& frame) noexcept;

// Actual elapsed microseconds when usable, otherwise a bounded nominal period.
std::uint64_t publication_delta_us(Clock::duration elapsed,
                                    std::chrono::milliseconds nominal) noexcept;
}
