// SPDX-FileCopyrightText: 2026 Fritchii contributors
// SPDX-License-Identifier: GPL-3.0-or-later
#include "backend.hpp"

#include <stdexcept>
#include <thread>

namespace winmotion {
struct Reader::Impl {
    Options options;
    std::shared_ptr<detail::State> state;
    std::jthread worker;
};

Reader::Reader(Options options) {
    if (options.interval.count() < 1 || options.interval.count() > 1000 ||
        options.gyro_timeout < options.interval || options.gyro_timeout.count() > 10000) {
        throw std::invalid_argument("WinMotion: invalid interval or gyro timeout");
    }
    impl_ = std::make_unique<Impl>();
    impl_->options = options;
    impl_->state = std::make_shared<detail::State>(options.gyro_timeout);
}

Reader::~Reader() { stop(); }

void Reader::start() {
    if (impl_->worker.joinable()) return;
#if WINMOTION_NATIVE
    impl_->state->begin(Status::discovering);
    try {
        impl_->worker = std::jthread([options = impl_->options, state = impl_->state](
                                         std::stop_token stop) {
            try {
                detail::run(options, state, stop);
            } catch (...) {
                state->begin(Status::error);
            }
        });
    } catch (...) {
        impl_->state->begin(Status::stopped);
        throw;
    }
#else
    if (snapshot().status != Status::unsupported) impl_->state->begin(Status::unsupported);
#endif
}

void Reader::stop() {
    if (impl_->worker.joinable()) {
        impl_->worker.request_stop();
        impl_->worker.join();
    }
    if (snapshot().status != Status::stopped) impl_->state->begin(Status::stopped);
}

Snapshot Reader::snapshot() const { return impl_->state->read(Clock::now()); }

const char* status_name(Status status) noexcept {
    switch (status) {
    case Status::stopped: return "stopped";
    case Status::unsupported: return "unsupported platform";
    case Status::discovering: return "discovering";
    case Status::missing: return "missing sensor";
    case Status::waiting: return "waiting for readings";
    case Status::ready: return "ready";
    case Status::error: return "sensor error";
    }
    return "unknown";
}

ControllerSample lichii_axes(const Snapshot& frame) noexcept {
    const auto& a = frame.gravity_units;
    const auto& g = frame.degrees_per_second;
    return {{static_cast<float>(a[0]), static_cast<float>(-a[2]), static_cast<float>(a[1])},
            {static_cast<float>(g[0] / 360.), static_cast<float>(-g[2] / 360.),
             static_cast<float>(g[1] / 360.)}};
}

std::uint64_t publication_delta_us(Clock::duration elapsed,
                                    std::chrono::milliseconds nominal) noexcept {
    using namespace std::chrono;
    const auto delta = duration_cast<microseconds>(elapsed).count();
    const auto fallback = duration_cast<microseconds>(
        std::clamp(nominal, milliseconds{1}, milliseconds{100})).count();
    return static_cast<std::uint64_t>(delta > 0 && delta <= 100000 ? delta : fallback);
}
}
