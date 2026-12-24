// SPDX-License-Identifier: MIT
#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <string>

namespace AllyXMotion {
// Coordinates match DSU's documented convention, but no DSU/network code is used.
struct Sample {
    std::array<float, 3> acceleration{}; // g
    std::array<float, 3> rotation{};     // pitch, yaw, roll in degrees/second
    std::int64_t timestamp_us{};
    std::uint64_t sequence{};
    bool valid{};
    bool fresh{}; // False during an idle/reporting gap; rotation is then zero.
};
class Reader {
public:
    Reader();
    ~Reader();
    Reader(const Reader&) = delete;
    Reader& operator=(const Reader&) = delete;
    Sample Read() const;
    std::string Status() const;
    static bool IsAllyX();
private:
    struct Impl;
    std::shared_ptr<Impl> impl;
};
}
