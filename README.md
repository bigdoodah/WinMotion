![WinMotion • Native motion for Windows handhelds](docs/banner.png)

# WinMotion

**Tilt your handheld to aim. Keep your usual buttons and sticks.** WinMotion lets an emulator read the built-in gyroscope and accelerometer through Windows. Motion stays inside the emulator process. You can leave Cemuhook, DSU servers and virtual controllers out of the setup.

### Gyro aiming in Lichii · 31 seconds

Watch the crosshair follow the tilt of the ROG Ally X. The demo also shows where to select **Use built-in Windows motion** in controller settings.

https://github.com/user-attachments/assets/c0155ce4-e51e-4b3a-9574-b7f8b39a76ed

### [Download Lichii with WinMotion for Windows x64 (ZIP, 108 MiB)](https://github.com/bigdoodah/WinMotion/releases/download/lichii-pr3855-099a4a2/WinMotion-AllyX-099a4a2.zip)

**No GitHub account required.** This portable community prerelease includes Lichii and WinMotion. Extract the entire ZIP into a new writable folder, keep the included `user` folder beside `lichii.exe`, and use a separate test profile. Leave your existing installation untouched.

[Setup, checksums and matching source](https://github.com/bigdoodah/WinMotion/releases/tag/lichii-pr3855-099a4a2) · [Report your results](https://github.com/bigdoodah/WinMotion/issues/new?template=gameplay.yml)

[**Set up motion**](docs/PLAY.md) · [**Test your handheld**](docs/HARDWARE.md) · [**Build or integrate**](docs/DEVELOPERS.md) · [**Read the story (PDF)**](docs/WinMotion.pdf)

## [Lichii PR #3855](https://github.com/zortos293/Lichii/pull/3855) · Native Windows motion

The proposed Lichii integration lets you select the handheld’s sensors for motion while keeping your usual gamepad controls. **The pull request is open.** The test results below apply to the Windows x64 build of commit [`099a4a2`](https://github.com/zortos293/Lichii/pull/3855/commits/099a4a24c265e9f2e4a6269ffc778410c966e423).

**December 24, 2026 · ASUS ROG Ally X (2024, RC72LA)**

The PR author tested the portable build on the device and reported **5 of 5 checks passed**.

- The controller preview responded to tilting and rotating the handheld.
- The motion input stayed steady when the handheld was still.
- Motion worked again after switching it off and back on in settings.
- Motion resumed after sleep without restarting Lichii or rebinding controls.
- Motion controls worked in-game.

[Automated checks](https://github.com/bigdoodah/Lichii/actions/runs/51673056854/job/159729924286) on the same revision also passed, including all **44 Lichii tests** and **2 WinMotion tests**.

[Review PR #3855](https://github.com/zortos293/Lichii/pull/3855) · [Portable release and test instructions](https://github.com/bigdoodah/WinMotion/releases/tag/lichii-pr3855-099a4a2)

## Can I use it today?

**Have a compatible build?** Find the motion setting for your emulator below. If the option is missing, check which build you installed. These features were tested in community builds on a **2024 ASUS ROG Ally X (RC72LA)**. Official releases may differ.

**Building from source?** [Download the current source](https://github.com/bigdoodah/WinMotion/archive/refs/heads/main.zip) or clone this repository. The repository source ZIP is a C++20 developer preview with a sensor diagnostic and integration patches. It contains no emulator installer. Copying the source ZIP into an emulator folder won’t enable motion.

## Four emulators on the Ally X

| Emulator | Where to look | What we tested |
| --- | --- | --- |
| [Lichii](examples/lichii/) · Switch | Right-click a motion binding → **Use built-in Windows motion** | All five hardware checks passed on [PR #3855](https://github.com/zortos293/Lichii/pull/3855), including in-game motion and sleep/wake. See also the [596/650 patch](examples/lichii/lichii-build596-winmotion.patch). |
| [Eden](examples/eden/) · Switch | Right-click a motion binding → **Use Ally X native motion** | Motion in the custom 0.2.1 build. The separate mainline example still needs gameplay testing. |
| [Azahar](examples/azahar/) · 3DS | **Motion / Touch** → **Built-in Windows motion (WinMotion)** | Aiming in *Ocarina of Time 3D* and sleep/wake on 2127.0.1. |
| [Dolphin](examples/dolphin/) · Wii | Emulated Wii Remote → [Ally X profile](examples/dolphin/Ally%20X%20-%20Wii%20and%20Nunchuk.ini) | Wii Remote motion in a custom Dolphin build. The included patch targets 2606a. |

The original Eden and Dolphin builds used earlier readers called **Native Motion**. The newer library separates sensor input from each emulator’s controls. See the [test notes](docs/PLAY.md) for the differences.

## Help test a second handheld

Does your device report **both** sensors? Can you make a small aiming correction, stop without drifting, and resume after sleep? A clear failure report helps us as much as a successful test.

[Run the diagnostic](docs/HARDWARE.md) · [Report hardware results](https://github.com/bigdoodah/WinMotion/issues/new?template=hardware.yml) · [Share a gameplay test](https://github.com/bigdoodah/WinMotion/issues/new?template=gameplay.yml)

## For emulator maintainers

Start with the [public API](include/winmotion/winmotion.hpp), [Windows reader](src/windows.cpp) and [integration guide](docs/DEVELOPERS.md). The host chooses the controller, coordinate mapping and units. Existing gamepad input can stay in place.

[Review Lichii PR #3855](https://github.com/zortos293/Lichii/pull/3855) · [Earlier Lichii-Ally work (#5)](https://github.com/Syyrhc/Lichii-Ally/pull/5) · [Contributing](CONTRIBUTING.md) · [Build checks](https://github.com/bigdoodah/WinMotion/actions/workflows/ci.yml)

## How we got here

We first built a Cemuhook-compatible server to get the Ally X’s motion into games. Then we asked a simpler question. If Windows can read the sensors, why can’t the emulator? [The two-page story](docs/WinMotion.pdf) follows that experiment through four emulators, fine aiming, update tools and automatic sensor recovery.

[Project milestones](docs/PLAY.md#related-tools) · [Original 0.1.0 source archive](WinMotion-0.1.0-preview-source.zip) · [Project icon](docs/icon.png)

WinMotion is an independent community project. [GPL-3.0-or-later](LICENSE) · [Attribution and example licenses](NOTICE.md)
