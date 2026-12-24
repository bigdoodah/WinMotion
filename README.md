![WinMotion • Native motion for Windows handhelds](docs/banner.png)

# WinMotion

**Tilt your handheld to aim. Keep your usual buttons and sticks.** WinMotion lets an emulator read the built-in gyroscope and accelerometer through Windows. Motion stays inside the emulator process. You can leave Cemuhook, DSU servers and virtual controllers out of the setup.

[**Set up motion**](docs/PLAY.md) · [**Test your handheld**](docs/HARDWARE.md) · [**Build or integrate**](docs/DEVELOPERS.md) · [**Read the story (PDF)**](docs/WinMotion.pdf)

## Can I use it today?

**Have a compatible build?** Find the motion setting for your emulator below. If the option is missing, check which build you installed. These features were tested in community builds on a **2024 ASUS ROG Ally X (RC72LA)**. Official releases may differ.

**Starting from scratch?** [Download the current source](https://github.com/bigdoodah/WinMotion/archive/refs/heads/main.zip) or clone this repository. The public package is a C++20 developer preview with a sensor diagnostic and integration patches. It contains no emulator installer. Copying the ZIP into an emulator folder won’t enable motion.

## Four emulators on the Ally X

| Emulator | Where to look | What we tested |
| --- | --- | --- |
| [Lichii](examples/lichii/) · Switch | Right-click a motion binding → **Use built-in Windows motion** | Gyro aiming and sleep/wake on build 386. Later [596/650 patch](examples/lichii/lichii-build596-winmotion.patch) included. |
| [Eden](examples/eden/) · Switch | Right-click a motion binding → **Use Ally X native motion** | Motion in the custom 0.2.1 build. The separate mainline example still needs gameplay testing. |
| [Azahar](examples/azahar/) · 3DS | **Motion / Touch** → **Built-in Windows motion (WinMotion)** | Aiming in *Ocarina of Time 3D* and sleep/wake on 2127.0.1. |
| [Dolphin](examples/dolphin/) · Wii | Emulated Wii Remote → [Ally X profile](examples/dolphin/Ally%20X%20-%20Wii%20and%20Nunchuk.ini) | Wii Remote motion in a custom Dolphin build. The included patch targets 2606a. |

The original Eden and Dolphin builds used earlier readers called **Native Motion**. The newer library separates sensor input from each emulator’s controls. See the [test notes](docs/PLAY.md) for the differences.

## Help test a second handheld

Does your device report **both** sensors? Can you make a small aiming correction, stop without drifting, and resume after sleep? A clear failure report helps us as much as a successful test.

[Run the diagnostic](docs/HARDWARE.md) · [Report hardware results](https://github.com/bigdoodah/WinMotion/issues/new?template=hardware.yml) · [Share a gameplay test](https://github.com/bigdoodah/WinMotion/issues/new?template=gameplay.yml)

## For emulator maintainers

Start with the [public API](include/winmotion/winmotion.hpp), [Windows reader](src/windows.cpp) and [integration guide](docs/DEVELOPERS.md). The host chooses the controller, coordinate mapping and units. Existing gamepad input can stay in place.

[Review the Lichii-Ally proposal #5](https://github.com/Syyrhc/Lichii-Ally/pull/5) · [Contributing](CONTRIBUTING.md) · [Build checks](https://github.com/bigdoodah/WinMotion/actions/workflows/ci.yml)

## How we got here

We first built a Cemuhook-compatible server to get the Ally X’s motion into games. Then we asked a simpler question. If Windows can read the sensors, why can’t the emulator? [The two-page story](docs/WinMotion.pdf) follows that experiment through four emulators, fine aiming, update tools and automatic sensor recovery.

[Project milestones](docs/PLAY.md#related-tools) · [Original 0.1.0 source archive](WinMotion-0.1.0-preview-source.zip) · [Project icon](docs/icon.png)

WinMotion is an independent community project. [GPL-3.0-or-later](LICENSE) · [Attribution and example licenses](NOTICE.md)
