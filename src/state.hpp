// SPDX-FileCopyrightText: 2026 Fritchii contributors
// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <algorithm>
#include <cmath>
#include <mutex>
#include "winmotion/winmotion.hpp"

namespace winmotion::detail {
class State {
public:
    explicit State(std::chrono::milliseconds timeout) : timeout_(timeout) {}

    std::uint64_t begin(Status status) {
        std::scoped_lock lock(mutex_);
        data_ = {};
        data_.session = ++generation_;
        data_.status = status;
        return generation_;
    }

    void configure(std::uint64_t session, Status status, SensorInfo gyro = {},
                   SensorInfo accel = {}, std::uint32_t error = 0) {
        std::scoped_lock lock(mutex_);
        if (session != generation_) return;
        data_.status = status;
        data_.gyro = gyro;
        data_.accel = accel;
        data_.hresult = error;
        if (status == Status::waiting && data_.has_pair()) data_.status = Status::ready;
    }

    void report(std::uint64_t session, bool gyro, Vec3 value, std::int64_t ticks,
                Clock::time_point arrival) {
        if (ticks <= 0 || !std::all_of(value.begin(), value.end(), [](double v) {
                return std::isfinite(v);
            })) return;
        std::scoped_lock lock(mutex_);
        if (session != generation_) return;
        auto& previous = gyro ? data_.gyro_ticks : data_.accel_ticks;
        if (ticks <= previous) return;
        previous = ticks;
        if (gyro) {
            data_.degrees_per_second = value;
            ++data_.gyro_reports;
            gyro_arrival_ = arrival;
        } else {
            data_.gravity_units = value;
            ++data_.accel_reports;
        }
        if (data_.status == Status::waiting && data_.has_pair()) data_.status = Status::ready;
    }

    Snapshot read(Clock::time_point now) const {
        std::scoped_lock lock(mutex_);
        auto result = data_;
        result.gyro_fresh = result.gyro_reports != 0 && now >= gyro_arrival_ &&
                            now - gyro_arrival_ < timeout_;
        if (!result.gyro_fresh) result.degrees_per_second = {};
        return result;
    }

private:
    const std::chrono::milliseconds timeout_;
    mutable std::mutex mutex_;
    Snapshot data_;
    Clock::time_point gyro_arrival_{};
    std::uint64_t generation_{};
};
}
