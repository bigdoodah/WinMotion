# WinMotion 0.1.0 source preview

Native gyro and accelerometer input for Windows handhelds. WinMotion reads the built-in sensors through the Windows Sensors API while your usual gamepad handles buttons and sticks. No DSU server, virtual controller, or background app is needed.

**[Download the source preview](./WinMotion-0.1.0-preview-source.zip)**

The ZIP contains the C++20 library, CMake project, sensor diagnostic, tests, GitHub Actions configuration, documentation, and integration patches. Extract it first. This is a developer preview, not an installer or a drop-in add-on for existing emulator binaries. A host app needs to integrate it.

## What has been tested

| Windows test build | Hardware | Result |
| --- | --- | --- |
| Lichii 386 | ASUS ROG Ally X (2024) | In-game gyro aiming and sleep/wake passed |
| Azahar 2127.0.1 | ASUS ROG Ally X (2024) | In-game gyro aiming in Ocarina of Time 3D and sleep/wake passed |
| Eden | Not yet verified | Example patch only |

These results apply to the WinMotion test builds, not official emulator releases. Other handhelds aren't verified yet.

## Try it or integrate it

Open the extracted README for the Windows build and sensor diagnostic instructions. If you test another handheld, please include the exact model, Windows version, whether the gyro and accelerometer were detected, and whether motion still worked after sleep.

- [Report your hardware results](https://github.com/bigdoodah/WinMotion/issues/new)
- [Follow the Lichii-Ally integration discussion](https://github.com/Syyrhc/Lichii-Ally/pull/5#issuecomment-7202934007)

GPL-3.0-or-later. See [LICENSE](LICENSE) and the included NOTICE and example-specific attribution.
