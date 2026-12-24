// SPDX-License-Identifier: GPL-3.0-or-later
#include "winmotion/winmotion.hpp"

#include <algorithm>
#include <exception>
#include <charconv>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <thread>

namespace {
bool number(std::string_view s, unsigned& v) {
    const auto end = s.data() + s.size();
    const auto [last, error] = std::from_chars(s.data(), end, v);
    return error == std::errc{} && last == end;
}
void info(std::string_view label, winmotion::SensorInfo s) {
    std::cerr << label << ": detected=" << std::boolalpha << s.detected
              << ", minimum_ms=" << s.minimum_interval_ms
              << ", configured_ms=" << s.configured_interval_ms
              << ", continuous_request_accepted=" << s.continuous_requested << '\n';
}
}

int main(int argc, char** argv) {
    using namespace std::chrono;
    unsigned seconds = 10, interval = 10;
    bool csv = false, landscape = true, continuous = true;
    for (int i = 1; i < argc; ++i) {
        const std::string_view key{argv[i]};
        if (key == "--help") {
            std::cout << "winmotion-diagnose [--seconds 1..300] [--interval-ms 1..1000]"
                         " [--csv] [--driver-axes] [--driver-thresholds]\n";
            return 0;
        }
        if (key == "--csv") csv = true;
        else if (key == "--driver-axes") landscape = false;
        else if (key == "--driver-thresholds") continuous = false;
        else if (key == "--seconds" && i + 1 < argc && number(argv[++i], seconds)) {}
        else if (key == "--interval-ms" && i + 1 < argc && number(argv[++i], interval)) {}
        else { std::cerr << "Invalid argument. Use --help.\n"; return 2; }
    }
    if (seconds < 1 || seconds > 300 || interval < 1 || interval > 1000) return 2;
    try {
        winmotion::Reader reader({milliseconds{interval}, milliseconds{std::max(interval, 100u)},
                                   landscape, continuous});
        reader.start();
        if (reader.snapshot().status == winmotion::Status::unsupported) {
            std::cerr << "Windows Sensors API is unavailable on this platform.\n";
            return 1;
        }
        if (csv) {
            std::cout << "elapsed_ms,session,gyro_reports,accel_reports,gyro_ticks,accel_ticks,"
                         "gyro_fresh,gx_deg_s,gy_deg_s,gz_deg_s,ax_g,ay_g,az_g\n";
            std::cout << std::setprecision(10);
        }
        const auto start = winmotion::Clock::now();
        auto prev = reader.snapshot();
        auto last = prev;
        std::uint64_t ng = 0, na = 0;
        bool saw_pair = false;
        for (auto tick = start; tick < start + std::chrono::seconds{seconds};) {
            std::this_thread::sleep_until(tick);
            last = reader.snapshot();
            saw_pair |= last.status == winmotion::Status::ready;
            ng += last.session == prev.session ? last.gyro_reports - prev.gyro_reports
                                               : last.gyro_reports;
            na += last.session == prev.session ? last.accel_reports - prev.accel_reports
                                               : last.accel_reports;
            if (last.status != prev.status || last.session != prev.session) {
                std::cerr << "Session " << last.session << ": " << winmotion::status_name(last.status)
                          << " (HRESULT 0x" << std::hex << last.hresult << std::dec << ")\n";
            }
            if (csv && last.status == winmotion::Status::ready) {
                std::cout << duration_cast<milliseconds>(winmotion::Clock::now() - start).count()
                          << ',' << last.session << ',' << last.gyro_reports << ','
                          << last.accel_reports << ',' << last.gyro_ticks << ',' << last.accel_ticks
                          << ',' << last.gyro_fresh;
                for (const auto v : last.degrees_per_second) std::cout << ',' << v;
                for (const auto v : last.gravity_units) std::cout << ',' << v;
                std::cout << '\n';
            }
            prev = last;
            // No catch-up sampling if the application was suspended.
            tick = winmotion::Clock::now() + milliseconds{csv ? std::min(interval, 50u) : 50u};
        }
        const auto elapsed = duration<double>(winmotion::Clock::now() - start).count();
        reader.stop();
        std::cerr << "Final status: " << winmotion::status_name(last.status)
                  << ", ready seen=" << std::boolalpha << saw_pair << '\n';
        info("Gyrometer", last.gyro);
        info("Accelerometer", last.accel);
        std::cerr << "Approx. accepted reports/s over whole window: gyro=" << ng / elapsed
                  << ", accel=" << na / elapsed
                  << ". These are report rates, not latency measurements.\n";
        return saw_pair ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 2;
    }
}
