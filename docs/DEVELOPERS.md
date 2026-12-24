# Build and integrate WinMotion

Run the following from the repository root. The library is version 0.1.0. For emulator-specific source revisions see [the examples](../examples/).

## Build and run


On Windows, use an x64 Visual Studio 2022 developer environment with Desktop
development with C++, MSVC or clang-cl, the C++/WinRT headers and
`WindowsApp.lib` from Windows SDK 10.0.19041 or newer, and CMake 3.21+.
The project downloads no dependencies. Use a recent Windows 11 installation
with an enabled sensor driver for the first hardware test.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
.\build\Release\winmotion-diagnose.exe --seconds 20 --interval-ms 10
cmd /c ".\build\Release\winmotion-diagnose.exe --seconds 20 --csv > motion.csv"
```

The diagnostic prints per-sensor detection, report intervals, counter-based
observed rates and WinRT errors to stderr. CSV on stdout is an optional
time series of the latest readings, not a raw event dump. A ready pair is exit
0, no usable pair is exit 1, and invalid arguments or a local software error
give exit 2. Move the handheld gently during the test. Some drivers report
less often when stationary. See [the hardware checklist](HARDWARE.md).

Non-Windows builds expose the same interface and a deliberate unsupported
stub. They are useful for running sensor-independent tests, not for reading
sensors. Build tests or tools separately with `WINMOTION_BUILD_TESTS` or
`WINMOTION_BUILD_TOOLS`. Both are off by default when embedded.

## Add to a CMake project

```cmake
add_subdirectory(third_party/WinMotion)
target_link_libraries(my_app PRIVATE WinMotion::WinMotion)
```

Or install with `cmake --install build --config Release --prefix stage`
and use `find_package(WinMotion 0.1 CONFIG REQUIRED)` with that prefix on
`CMAKE_PREFIX_PATH`. Match your host's architecture and MSVC runtime when
using the installed static library. Embedding source is preferable for
emulator builds with custom toolchain flags.

```cpp
#include <winmotion/winmotion.hpp>

// Keep the reader alive while the motion source is enabled.
winmotion::Reader motion;
motion.start();

// In the host's input tick:
const auto state = motion.snapshot();
if (state.status == winmotion::Status::ready && state.has_pair()) {
    // Pass state.gravity_units and state.degrees_per_second to your motion path.
    // Use state.gyro_fresh to distinguish live rotation from the safe zero.
}

// At source disable or shutdown (destruction also stops the reader):
motion.stop();
```

- Start and stop from one owner thread. Snapshots are safe to read concurrently.
  Discovery and WinRT callbacks don't run on the UI thread. Stop joins the
  worker and revokes subscriptions.
- The library accepts only finite readings with advancing per-sensor timestamps.
  Timestamps are WinRT 100 ns ticks, not host frame deltas. Gyro and accel
  are independent streams and need not have the same timestamp.
- Default input is landscape, 10 ms requested. The request is raised to the
  slower advertised sensor minimum. Drivers decide the actual report cadence.
  Zero thresholds are requested when supported and settings are restored on a
  best-effort basis. Use one reader per process to avoid racing sensor settings.
- Status becomes ready after both sensors report. The last gravity reading is
  held during idle gaps. Rotation is zeroed after 100 ms by default.
  Ready means a pair was received, not that both sensors are still streaming.
  The library does not fuse orientation, calibrate bias, or pick an emulator
  controller slot.
- Discovery retries when devices are missing or no initial pair arrives.
  An already-ready sensor may simply be quiet, so WinMotion doesn't repeatedly
  reopen it on idle. For suspend/resume, call stop then start from the host's
  lifecycle handler, or toggle the source if the stream stops advancing.
- The supplied `lichii_axes` helper maps landscape axes `(x, -z, y)` and
  converts deg/s to turns/s. It is not applied to the public native readings.

## Community and provenance

- [Report a hardware result](https://github.com/bigdoodah/WinMotion/issues/new/choose).
- [Lichii-Ally PR #5 and hardware report](https://github.com/Syyrhc/Lichii-Ally/pull/5#issuecomment-7202934007).
- [Hardware checklist](HARDWARE.md).

GPL-3.0-or-later. See [LICENSE](../LICENSE) and [NOTICE.md](../NOTICE.md).
