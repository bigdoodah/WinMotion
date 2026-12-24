// SPDX-License-Identifier: GPL-3.0-or-later
#include "state.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <thread>

using namespace winmotion;
using namespace std::chrono_literals;

#define CHECK(expr) do { if (!(expr)) { std::cerr << "Failed line " << __LINE__ \
    << ": " << #expr << '\n'; std::exit(1); } } while (false)

int main() {
    detail::State state(100ms);
    const Clock::time_point t{1s};
    const auto first = state.begin(Status::discovering);
    state.configure(first, Status::waiting, {true, false, 10, 20}, {true, true, 20, 20});
    state.report(first, true, {360., -90., 180.}, 100, t);
    CHECK(!state.read(t).has_pair());
    state.report(first, false, {0.25, 0.5, -1.}, 70, t);
    const auto live = state.read(t);
    CHECK(live.status == Status::ready && live.gyro_fresh && live.has_pair());
    CHECK(live.accel.configured_interval_ms == 20);
    const auto sample = lichii_axes(live);
    CHECK((sample.acceleration == std::array{0.25f, 1.0f, 0.5f}));
    CHECK((sample.turns_per_second == std::array{1.0f, -0.5f, -0.25f}));
    state.report(first, true, {999., 0., 0.}, 100, t + 90ms);
    state.report(first, true, {999., 0., 0.}, 99, t + 95ms);
    state.report(first, true, {std::numeric_limits<double>::infinity(), 0., 0.}, 101, t + 95ms);
    state.report(first, false, {0., 0., 0.}, 0, t + 95ms);
    CHECK(state.read(t + 99ms).gyro_fresh);
    CHECK(!state.read(t + 100ms).gyro_fresh);
    CHECK(!state.read(t - 1ms).gyro_fresh);
    CHECK(state.read(t + 100ms).degrees_per_second == Vec3{});
    CHECK(state.read(t + 100ms).gravity_units == live.gravity_units);
    CHECK(state.read(t + 100ms).gyro_reports == 1);
    CHECK(state.read(t + 100ms).accel_reports == 1);

    const auto next = state.begin(Status::waiting);
    state.report(first, false, {0., 0., 0.}, 200, t);
    state.report(first, true, {1., 0., 0.}, 200, t);
    state.configure(first, Status::error);
    CHECK(state.read(t).status == Status::waiting && state.read(t).gyro_reports == 0);
    // Independent streams and concurrent callback/snapshot use.
    std::jthread g([&] { for (int i = 1; i <= 1000; ++i) state.report(next, true, {}, i, t); });
    std::jthread a([&] { for (int i = 1; i <= 1000; ++i) state.report(next, false, {}, i, t); });
    for (int i = 0; i < 1000; ++i) {
        const auto s = state.read(t);
        CHECK(s.session == next);
        CHECK(s.has_pair() == (s.status == Status::ready));
    }
    a.join();
    g.join();
    CHECK(state.read(t).gyro_reports == 1000 && state.read(t).accel_reports == 1000);
    CHECK(publication_delta_us(17ms, 10ms) == 17000);
    CHECK(publication_delta_us(2s, 10ms) == 10000);
    CHECK(publication_delta_us(-1ms, 10ms) == 10000);
    CHECK(publication_delta_us(0ms, 1000ms) == 100000);

    try { Reader invalid({0ms}); CHECK(false); } catch (const std::invalid_argument&) {}
    Reader reader;
    CHECK(reader.snapshot().status == Status::stopped);
    reader.start();
    reader.start();
#ifndef _WIN32
    CHECK(reader.snapshot().status == Status::unsupported);
#endif
    reader.stop();
    CHECK(reader.snapshot().status == Status::stopped && !reader.snapshot().has_pair());
    reader.start();
    reader.stop();
    CHECK(reader.snapshot().status == Status::stopped);
}
