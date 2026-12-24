# Dolphin 2606a • Wii Remote motion

This earlier Ally X reader targets RC72LA. It is self-contained and predates the standalone library. See the [native reader license](LICENSE-native.txt). Dolphin code retains its upstream license.

## Configure an integrated build

1. Download the [Wii and Nunchuk preset](Ally%20X%20-%20Wii%20and%20Nunchuk.ini) using GitHub’s **Download raw file** button. In Dolphin choose **File → Open User Folder**. Place the INI in `Config/Profiles/Wiimote`. Back up an existing profile of the same name.
2. Open **Controllers → Wii Remote 1 → Emulated Wii Remote → Configure**. Load **Ally X - Wii and Nunchuk** and keep **XInput/0/Gamepad** selected.
3. Check that the motion bindings reference `AllyX/0/Ally X native motion`. Click the right stick to recenter. The left stick moves the Nunchuk, LB is C and LT is Z.

## Build from source

Use [Dolphin commit c77bbaa](https://github.com/dolphin-emu/dolphin/tree/c77bbaa0f372c3f72281602a8b087206706542cb) with recursive submodules. From that clean checkout, with WinMotion alongside it, run the following in an x64 Visual Studio developer shell. Set `$QT` to your Qt MSVC x64 root. The original build used Ninja, Qt 6.10.3 and the Windows 11 SDK.

```powershell
$patch = (Resolve-Path ../WinMotion/examples/dolphin/dolphin-native-motion.patch).Path
git apply --check $patch
# Continue only if the check succeeded.
git apply --index $patch
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_TESTS=OFF "-DCMAKE_PREFIX_PATH=$QT" "-DQt6_DIR=$QT/lib/cmake/Qt6"
cmake --build build --target dolphin-emu --parallel 4
```
