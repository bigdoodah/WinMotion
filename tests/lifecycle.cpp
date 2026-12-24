// SPDX-License-Identifier: GPL-3.0-or-later
#include "backend.hpp"

#include <atomic>
#include <condition_variable>
#include <cstdlib>
#include <thread>

namespace {
using namespace std::chrono_literals;
std::atomic<unsigned> starts{}, exits{};
void check(bool value) { if (!value) std::abort(); }
}

namespace winmotion::detail {
void run(const Options&, std::shared_ptr<State> state, std::stop_token stop) {
    ++starts;
    const auto current = state->begin(Status::waiting);
    state->report(current, false, {0., 0., 1.}, 1, Clock::now());
    state->report(current, true, {1., 0., 0.}, 1, Clock::now());
    std::mutex mutex;
    std::condition_variable_any cv;
    std::unique_lock lock(mutex);
    cv.wait(lock, stop, [] { return false; });
    ++exits;
}
}

int main() {
    using namespace winmotion;
    for (unsigned i = 1; i <= 3; ++i) {
        Reader r;
        r.start();
        r.start();
        const auto deadline = Clock::now() + 3s;
        while (r.snapshot().status != Status::ready && Clock::now() < deadline)
            std::this_thread::sleep_for(1ms);
        check(r.snapshot().has_pair());
        check(starts == i && exits == i - 1);
        if (i < 3) {
            r.stop();
            r.stop();
            check(exits == i && r.snapshot().status == Status::stopped);
            check(!r.snapshot().has_pair());
        }
    }
    check(starts == 3 && exits == 3);
}
