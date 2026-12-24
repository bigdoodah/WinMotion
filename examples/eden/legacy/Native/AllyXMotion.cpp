// SPDX-License-Identifier: MIT
#include "AllyXMotion.h"
#ifdef _MSC_VER
// C++/WinRT delegates are COM objects destroyed through Release(), not delete.
#pragma warning(push)
#pragma warning(disable: 4265)
#endif
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Devices.Sensors.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <windows.h>

#pragma comment(lib, "windowsapp.lib")
#pragma comment(lib, "advapi32.lib")

namespace AllyXMotion {
using Clock = std::chrono::steady_clock;
using namespace winrt::Windows::Devices::Sensors;
struct Reader::Impl {
    struct State {
        mutable std::mutex mutex;
        Sample sample;
        Clock::time_point accel_time{}, gyro_time{};
        std::int64_t accel_timestamp{}, gyro_timestamp{};
        std::string status = "Starting sensors";
        void Accel(AccelerometerReading const& r) {
            if (!r) return;
            const auto timestamp = r.Timestamp().time_since_epoch().count();
            if (std::abs((winrt::clock::now() - r.Timestamp()).count()) > 5000000) return;
            const std::array<float, 3> value = {
                float(r.AccelerationX()), float(r.AccelerationZ()), -float(r.AccelerationY())};
            if (!std::all_of(value.begin(), value.end(), [](float f) { return std::isfinite(f); })) return;
            std::lock_guard lock(mutex);
            if (timestamp <= accel_timestamp) return;
            accel_timestamp = timestamp;
            sample.acceleration = value;
            accel_time = Clock::now();
        }
        void Gyro(GyrometerReading const& r) {
            if (!r) return;
            const auto timestamp = r.Timestamp().time_since_epoch().count();
            if (std::abs((winrt::clock::now() - r.Timestamp()).count()) > 5000000) return;
            const std::array<float, 3> value = {
                float(r.AngularVelocityX()), -float(r.AngularVelocityY()), float(r.AngularVelocityZ())};
            if (!std::all_of(value.begin(), value.end(), [](float f) { return std::isfinite(f); })) return;
            std::lock_guard lock(mutex);
            if (timestamp <= gyro_timestamp) return;
            gyro_timestamp = timestamp;
            sample.rotation = value;
            gyro_time = Clock::now();
            sample.timestamp_us = timestamp / 10;
            ++sample.sequence;
        }
    };
    std::shared_ptr<State> state = std::make_shared<State>();
    std::mutex wait_mutex;
    std::condition_variable_any wake;
    std::jthread worker;

    Impl() : worker([this](std::stop_token stop) { Run(stop); }) {}
    ~Impl() { worker.request_stop(); wake.notify_all(); worker.join(); }

    void Wait(std::stop_token stop, std::chrono::milliseconds duration) {
        std::unique_lock lock(wait_mutex);
        wake.wait_for(lock, stop, duration, [] { return false; });
    }
    void SetStatus(std::string status) {
        std::lock_guard lock(state->mutex);
        state->status = std::move(status);
        state->sample.valid = false;
        state->accel_timestamp = state->gyro_timestamp = 0;
        state->accel_time = state->gyro_time = {};
    }
    void Run(std::stop_token stop) noexcept {
        if (!Reader::IsAllyX()) { SetStatus("This sensor mapping requires a ROG Ally X RC72LA"); return; }
        try {
            winrt::init_apartment(winrt::apartment_type::multi_threaded);
            while (!stop.stop_requested()) {
                try {
                    auto accel = Accelerometer::GetDefault();
                    auto gyro = Gyrometer::GetDefault();
                    if (!accel || !gyro) {
                        SetStatus("Windows did not expose both motion sensors");
                        Wait(stop, std::chrono::seconds(2));
                        continue;
                    }
                    // Reject an unrelated external sensor selected as the Windows default.
                    if (winrt::to_string(accel.DeviceId()).find("BOSC0200") == std::string::npos ||
                        winrt::to_string(gyro.DeviceId()).find("BOSC0200") == std::string::npos) {
                        SetStatus("The default sensors are not the Ally X Bosch sensors");
                        Wait(stop, std::chrono::seconds(2));
                        continue;
                    }
                    accel.ReportInterval((std::max)(10u, accel.MinimumReportInterval()));
                    gyro.ReportInterval((std::max)(10u, gyro.MinimumReportInterval()));
                    // Use event delivery with the driver defaults. Synchronous polling can
                    // block for five seconds on this device while waiting for new readings.
                    // Callbacks own their state, never the Reader: safe during shutdown/removal.
                    auto ar = accel.ReadingChanged(winrt::auto_revoke, [s = state](auto const&, auto const& args) {
                        s->Accel(args.Reading());
                    });
                    auto gr = gyro.ReadingChanged(winrt::auto_revoke, [s = state](auto const&, auto const& args) {
                        s->Gyro(args.Reading());
                    });
                    {
                        std::lock_guard lock(state->mutex);
                        state->status = "Ally X native motion connected";
                    }
                    const auto started = Clock::now();
                    while (!stop.stop_requested()) {
                        Wait(stop, std::chrono::milliseconds(10));
                        std::lock_guard lock(state->mutex);
                        const auto now = Clock::now();
                        state->sample.valid = state->accel_timestamp != 0 && state->gyro_timestamp != 0;
                        // The driver may stop reporting at rest. Keep the measured gravity,
                        // zero old rotation in Read(), and let new events resume the stream.
                        if (!state->sample.valid && now - started > std::chrono::seconds(30)) break;
                    }
                    ar.revoke(); gr.revoke();
                    accel.ReportInterval(0); gyro.ReportInterval(0);
                    SetStatus("Sensors stopped; reconnecting");
                } catch (winrt::hresult_error const& e) {
                    SetStatus("Windows sensor error: " + winrt::to_string(e.message()));
                }
                if (!stop.stop_requested()) Wait(stop, std::chrono::seconds(1));
            }
            winrt::uninit_apartment();
        } catch (...) { SetStatus("Unable to initialize Windows motion sensors"); }
    }
};
bool Reader::IsAllyX() {
    wchar_t model[256]{};
    DWORD size = sizeof(model);
    return RegGetValueW(HKEY_LOCAL_MACHINE, L"HARDWARE\\DESCRIPTION\\System\\BIOS",
        L"SystemProductName", RRF_RT_REG_SZ, nullptr, model, &size) == ERROR_SUCCESS &&
        std::wstring_view(model).find(L"ROG Ally X RC72LA") != std::wstring_view::npos;
}
Reader::Reader() {
    // Enumeration dialogs and multiple emulated controllers share one subscription.
    static std::mutex mutex;
    static std::weak_ptr<Impl> shared;
    std::lock_guard lock(mutex);
    impl = shared.lock();
    if (!impl) { impl = std::make_shared<Impl>(); shared = impl; }
}
Reader::~Reader() = default;
Sample Reader::Read() const {
    std::lock_guard lock(impl->state->mutex);
    auto sample = impl->state->sample;
    const auto now = Clock::now();
    sample.fresh = sample.valid && now - impl->state->gyro_time < std::chrono::milliseconds(100);
    if (!sample.fresh) sample.rotation = {};
    if (!sample.valid) { sample.acceleration = {}; sample.rotation = {}; }
    return sample;
}
std::string Reader::Status() const {
    std::lock_guard lock(impl->state->mutex);
    return impl->state->status;
}
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif
